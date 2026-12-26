# GitHub Actions and decomp.dev

`lint` and `host-c11` run for every pull request, forks included, without game files: lint, Python errors and tool tests in the first; C11
syntax with gcc (64 and 32 bits) and clang and five host checks in the second. A zero initializer stands in for the disc-only boot texture.

Pull requests from forks do not run the retail builds, because the container holds game files. A maintainer builds them locally in three regions.

Only the retail builds need the **private** container image with game files.

## 1. The private build repository (`karamzov123/fzgx-build`)

1. Create a **private** repository from the
   [dtk-template-build](https://github.com/new?template_name=dtk-template-build&template_owner=encounter)
   template, named `fzgx-build`.
2. Add the game files under `orig/GFZE01/`, **only what the build needs**: run
   `uv run tools/prepare_orig.py --version GFZE01` in this repository first, then copy
   `orig/GFZE01/sys/main.dol`, `orig/GFZE01/files/fze.*.rel` and
   `orig/GFZE01/files/enemy_line/main.rel` (the derived, decrypted REL; `line__.bin`
   itself is not needed by the build).
   The regions (`docs/REGIONS.md`) add the same three kinds of file under `orig/GFZP01/`
   (`fzp.*.rel`) and `orig/GFZJ01/` (`fz.*.rel`), each from its Redump disc and run through
   `prepare_orig.py --version <VERSION>`: PAL disc sha1 `7db5630d62ffcc92e91b4112e73e3675a6cea401`,
   NTSC-J disc sha1 `937e94b572b4ec83fa5016239edd3976c8862887`. Every file must match
   `config/<VERSION>/build.sha1`. `karamzov123/fzgx-build` carries all three versions.
3. Let its action build the image, then in the package settings under
   "Manage Actions access" grant this repository (`karamzov123/fzero-gx-decomp`) the **Read** role.

The workflow in `.github/workflows/build.yml` pulls `ghcr.io/karamzov123/fzgx-build:main`,
copies `/orig` into the workspace, configures with `--compilers /compilers --binutils /binutils`,
builds `all_source progress build/GFZE01/report.json`, runs the shiftability test, and uploads the
report as the `GFZE01_report` artifact.

## 2. decomp.dev

Once the workflow is green on `main`, register the project at
<https://decomp.dev/manage/new> with this GitHub repository. decomp.dev reads the
`GFZE01_report` artifact of every run on the default branch and renders:

- shield badges: `https://decomp.dev/karamzov123/fzero-gx-decomp.svg?mode=shield&measure=code&label=Code&category=all`
  (`category` is `all`, `dol`, `modules`, or one of the extra categories in
  `configure.py`: `game`, `sdk`; `measure` is `code` or `data`);
- the live treemap: `https://decomp.dev/karamzov123/fzero-gx-decomp.svg?w=1024&h=320`;
- per-version badges: `https://decomp.dev/karamzov123/fzero-gx-decomp/GFZE01.svg?mode=shield`.

The README already embeds these URLs; they render once the first report is ingested.

## 3. What the report counts

`report.json` is objdiff's whole-project measurement: matched code bytes and functions
per unit, split into the categories above. Units are the per-function and per-TU C
files in `config/GFZE01/units.json`. Everything is built from source: C, and assembly for the
functions listed in `config/original_assembly.json`.
