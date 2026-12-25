"""Formats whole functions with .clang-format, leaving the rest of the file alone.

    format_functions.py [--write] [FILE ...]        functions with flat indentation or operators without spaces
    format_functions.py --write FILE:LINE ...       the function around a line

Without files it looks at all of src/ and include/. Without --write it only lists the functions. The tokens of a file never
change (checked). Line numbers do, so run the three-region gate afterwards: __LINE__ can reach the object.
"""
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]


def _blank(match):
    text = match[0]
    if text[0] == '/':
        return re.sub(r'[^\n]', ' ', text)
    return text[0] + 'x' * (len(text) - 2) + text[0]


def strip(text):
    """The text with comments, strings and the bodies of multi-line macros blanked; same lines and columns."""
    text = re.sub(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'', _blank, text, flags=re.S)
    return re.sub(r'(?m)^([ \t]*#[^\n]*\\)((?:\n[^\n]*\\)*\n[^\n]*)',
                  lambda m: m[1] + re.sub(r'[^\n]', '', m[2]), text)


def functions(lines):
    """(first line, last line) of every function; both arms of an #if start at the same depth."""
    found, depth, first, is_function, saved = [], 0, None, False, []
    for i, line in enumerate(lines):
        if line.lstrip().startswith('#'):
            word = line.replace(' ', '')
            if word.startswith('#if'):
                saved.append(depth)
            elif word.startswith('#el') and saved:
                depth = saved[-1]
            elif word.startswith('#endif') and saved:
                saved.pop()
            continue
        for char in line:
            if char == '{':
                if depth == 0:
                    first = i
                    while first and lines[first - 1].strip() and not lines[first - 1].rstrip().endswith((';', '}')) \
                            and lines[first - 1][0] not in '#/':
                        first -= 1
                    head = ''.join(lines[first:i + 1]).split('{')[0]
                    is_function = '(' in head and '=' not in head
                depth += 1
            elif char == '}':
                depth -= 1
                if depth == 0 and is_function:
                    found.append((first + 1, i + 1))
    if depth:
        raise ValueError('unbalanced braces')
    return found


def flat_lines(lines):
    """Statements that are not deeper than the line that opened their block."""
    blocks, flat, continued, saved, parens, indent = [], set(), False, [], 0, 0
    for i, line in enumerate(lines):
        text = line.strip()
        if not text:
            continue
        if text[0] == '#':
            continued, parens, word = False, 0, text.replace(' ', '')
            if word.startswith('#if'):
                saved.append(blocks[:])
            elif word.startswith('#el') and saved:
                blocks = saved[-1][:]
            elif word.startswith('#endif') and saved:
                saved.pop()
            continue
        if not continued:
            indent = len(line) - len(line.lstrip())
        if blocks and not continued and text[0] != '}' and not re.match(r'(case\b.*|default *|\w+ *):', text) \
                and indent <= blocks[-1]:
            flat.add(i + 1)
        for char in text:
            if char == '{':
                blocks.append(indent)
            elif char == '}' and blocks:
                blocks.pop()
        parens += text.count('(') - text.count(')')
        continued = parens > 0 or not text.endswith((';', '{', '}', ':', ','))
    return flat


DENSE = re.compile(r'\b(?:if|for|while|switch)\(|,(?=[\w*&(])|[\w\])](?:\+|(?<![0-9]e)-|==|!=|<=|>=|&&|\|\||=)(?=[\w(*&])')


def pick(text):
    lines = strip(text).split('\n')
    flat, picked = flat_lines(lines), []
    for first, last in functions(lines):
        body = '\n'.join(lines[first - 1:last])
        if re.search(r'\basm\b|\bnofralloc\b', body):
            continue
        if sum(first <= n <= last for n in flat) >= 2 or len(DENSE.findall(body)) >= 4:
            picked.append((first, last))
    return picked


def reformat(text, ranges):
    out = subprocess.run(['clang-format', f'--style=file:{ROOT / ".clang-format"}', '--assume-filename=a.c',
                          *(f'--lines={a}:{b}' for a, b in ranges)], input=text, capture_output=True, text=True, check=True).stdout
    if re.sub(r'\s+', '', out) != re.sub(r'\s+', '', text):
        raise ValueError('clang-format changed the tokens')
    return out


def main():
    args = [a for a in sys.argv[1:] if a != '--write']
    if not args:
        args = subprocess.run(['git', 'ls-files', 'src/*.c', 'include/*.h'], cwd=ROOT, capture_output=True, text=True).stdout.split()
    for arg in args:
        name, _, line = arg.partition(':')
        path = ROOT / name
        text = path.read_text()
        if line:
            ranges = [r for r in functions(strip(text).split('\n')) if r[0] <= int(line) <= r[1]]
        else:
            ranges = pick(text)
        if not ranges:
            continue
        if '--write' in sys.argv:
            path.write_text(reformat(text, ranges))
        print(f'{name}: ' + ', '.join(f'{a}-{b}' for a, b in ranges))


if __name__ == '__main__':
    main()
