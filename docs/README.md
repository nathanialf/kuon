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
| `usa/PROGRESS.md`, `usa/progress.json`, `usa/SURVEY.md` | `usa`'s progress, and its ELF's map |
| `usa/DIFFERENCES.md` | what `usa` differs from `aug2` in |

`NOTES.md` and `COOKBOOK.md` are local working notes and are not tracked.
