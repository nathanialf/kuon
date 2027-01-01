# docs

| file | what it is |
|---|---|
| `BUILDING.md` | requirements, the build's steps, the hooks |
| `MATCH.md` | the method for matching a function |
| `MATCH_VU.md` | what differs for the VU1 programs |
| `FINISHING.md` | the end state and the tickets that reach it |
| `DECISIONS.md` | compiler, linker and policy decisions with their measurements |
| `TARGETS.md` | the disc, the ELF, the toolchain |
| `NAMES.md` | which names an image gives, how many are derived and why, and the variables the link removed; the tables by `tools/names_report.py` |
| `INLINE_PROOF.md`, `PTCLMNG_PROOF.md`, `SGHMODE_PROOF.md` | what each construct the image does not attest is needed for; the tables are the output of `tools/proof/` |
| `AUDIT.md` | what differs when each exception is taken out: flags, link, allow lists, assembly, derived text; written by `tools/proof/audit.py` |
| `IRX.md` | the four IOP modules: what they are, what made them, why they are not built and not targets; the tables by `tools/irx_survey.py` |
| `SURVEY.md` | the ELF's map, written by `tools/survey_elf.py --md` |
| `LEGAL.md` | what is and is not in this repository |
| `index.html` | the progress dashboard (GitHub Pages) |
| `aug2/PROGRESS.md`, `aug2/progress.json` | `aug2`'s progress, written by `tools/progress.py` |
| `usa/PROGRESS.md`, `usa/progress.json`, `usa/SURVEY.md` | `usa`'s progress, and its ELF's map |
| `usa/DIFFERENCES.md` | what `usa` differs from `aug2` in |
| `pal/PROGRESS.md`, `pal/progress.json`, `pal/SURVEY.md` | `pal`'s progress, and its ELF's map |
| `pal/DIFFERENCES.md` | what `pal` differs from `aug2` in |
| `kor/PROGRESS.md`, `kor/progress.json`, `kor/SURVEY.md` | `kor`'s progress, and its ELF's map |
| `kor/DIFFERENCES.md` | what `kor` differs from `aug2` in |
| `jpn/PROGRESS.md`, `jpn/progress.json`, `jpn/SURVEY.md` | `jpn`'s progress, and its ELF's map |
| `jpn/DIFFERENCES.md` | what `jpn` differs from `aug2` in |
| `aug2/WHOLE_FILE.md` | the whole rebuilt file against the base, written by `tools/build.sh report` |

`NOTES.md` and `COOKBOOK.md` are local working notes and are not tracked.
