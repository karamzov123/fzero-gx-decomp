"""Reader for MWCC's register-allocator state in a live mwcceppc.exe process.

This is the GDB-independent base that mwcc132_snapshot.py specializes for GC/1.3.2. It takes a
`read_memory(address, size) -> bytes` callable, so it works under GDB (native wibo on Linux, or a
qemu-i386 stub) and on saved memory images alike. The version module sets the addresses below.

Layouts (GC/1.3.2, verified in a live process on 2026-12-14):
  PCode block:      +0x00 next, +0x04 previous, +0x14 first instruction, +0x18 last instruction,
                    +0x1C block index
  PCode instruction +0x00 next, +0x04 previous, +0x08 block, then version-specific fields
  interference graph: pointer to an array of node pointers indexed by virtual register; the
                    first 32 entries are the physical registers
  simplify stack:   a node list linked through node.next, head = last node pushed = first colored
"""
import struct

SUPPORTED_TARGETS = {}
PCODE_BLOCKS_ADDRESS = 0
INTERFERENCE_GRAPH_ADDRESS = 0
COALESCED_REGISTERS_ADDRESS = 0
PCODE_OPCODE_DESCRIPTORS_ADDRESS = 0
PCODE_MAX_OPCODE = 0
VIRTUAL_REGISTER_COUNT_ADDRESSES = {}
INITIAL_OBJECT_REGISTER_LAST_ADDRESSES = {}
COALESCE_RANGE_ADDRESSES = {}

CLASS_KEYS = {0: "gpr", 1: "fpr", 9: "vr"}
MAX_BLOCKS = 100000
MAX_INSTRUCTIONS = 1000000


class SnapshotError(Exception):
    pass


def decode_operand_format(fmt):
    """Split an opcode's operand format string ("D,A,SIMM") into its operand tokens."""
    tokens = [t for t in fmt.replace(";", ",").split(",") if t]
    return {"dynamic_operand_count": "*" in fmt, "operands": tokens}


class SnapshotReader:
    def __init__(self, read_memory, compiler="", target_sha256=""):
        self._read = read_memory
        self.compiler = compiler
        self.target = target_sha256
        self._opcode_descriptors = {}

    # -- primitive reads -------------------------------------------------------------------
    def u8(self, address):
        return self._read(address, 1)[0]

    def u16(self, address):
        return struct.unpack("<H", self._read(address, 2))[0]

    def s16(self, address):
        return struct.unpack("<h", self._read(address, 2))[0]

    def u32(self, address):
        return struct.unpack("<I", self._read(address, 4))[0]

    def c_string(self, address, limit=256):
        out = bytearray()
        while len(out) < limit:
            chunk = self._read(address + len(out), 16)
            end = chunk.find(b"\0")
            if end >= 0:
                out += chunk[:end]
                break
            out += chunk
        return out.decode("latin1")

    # -- version hooks ---------------------------------------------------------------------
    def instruction(self, address):
        raise NotImplementedError

    def interference_node(self, address):
        raise NotImplementedError

    def opcode_descriptor(self, opcode):
        raise NotImplementedError

    # -- PCode -----------------------------------------------------------------------------
    def blocks(self):
        result = []
        block = self.u32(PCODE_BLOCKS_ADDRESS)
        seen = set()
        while block and block not in seen and len(result) < MAX_BLOCKS:
            seen.add(block)
            first = self.u32(block + 0x14)
            last = self.u32(block + 0x18)
            instructions = []
            address = first
            while address and len(instructions) < MAX_INSTRUCTIONS:
                ins = self.instruction(address)
                instructions.append(ins)
                if address == last:
                    break
                address = ins["next"]
            result.append({"address": f"0x{block:08x}", "index": self.u32(block + 0x1C),
                           "next": f"0x{self.u32(block):08x}", "instructions": instructions})
            block = self.u32(block)
        return result

    def virtual_register_counts(self):
        return {key: self.u32(address) for key, address in VIRTUAL_REGISTER_COUNT_ADDRESSES.items()}

    def coalesce_ranges(self):
        out = {}
        for cls, (first, last) in COALESCE_RANGE_ADDRESSES.items():
            out[CLASS_KEYS.get(cls, str(cls))] = [self.u32(first), self.u32(last)]
        return out

    def snapshot(self, reg_class, program_counter=0):
        return {"format": "mwcc-allocator-snapshot-v1", "compiler": self.compiler,
                "program_counter": f"0x{program_counter:08x}",
                "virtual_register_counts": self.virtual_register_counts(),
                "coalesce_ranges": self.coalesce_ranges(), "blocks": self.blocks()}

    # -- coloring --------------------------------------------------------------------------
    def coalesced_roots(self, count):
        table = self.u32(COALESCED_REGISTERS_ADDRESS)
        if not table:
            return None
        raw = self._read(table, 2 * count)
        return list(struct.unpack(f"<{count}h", raw))

    def coloring_snapshot(self, reg_class, simplify_stack, program_counter=0):
        key = CLASS_KEYS.get(reg_class, "gpr")
        count = self.u32(VIRTUAL_REGISTER_COUNT_ADDRESSES[key])
        graph = self.u32(INTERFERENCE_GRAPH_ADDRESS)
        nodes = []
        for vreg in range(count):
            address = self.u32(graph + 4 * vreg) if graph else 0
            if address:
                nodes.append(self.interference_node(address))
        order = []
        seen = set()
        node = simplify_stack
        while node and node not in seen and len(order) < count + 1:
            seen.add(node)
            n = self.interference_node(node)
            order.append(n["virtual_register"])
            node = n["next"]
        return {"format": "mwcc-coloring-snapshot-v1", "compiler": self.compiler, "class": key,
                "program_counter": f"0x{program_counter:08x}", "virtual_register_count": count,
                "simplify_order": order, "coalesced": self.coalesced_roots(count), "nodes": nodes}
