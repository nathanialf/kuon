# The whole file: preview build of 2004-08-02

Written by `tools/build.sh report` (`tools/file_report.py`): the rebuilt ELF against the base,
part by part. A report; the gate's own comparison is `tools/whole_file.py`, and what is open, with the
reasons, `config/open.aug2.txt` (`docs/DECISIONS.md`, "The gate on the whole file"). The columns are explained in the tool's docstring.

| part | against the base |
|---|---|
| `ELF header` | e_shoff 5677156, want 5677844 |
| `program header 0` | equal |
| `program header 1` | equal |
| `(null)` | equal |
| `.shstrtab` | equal |
| `.strtab` | differs: 96461 bytes, want 97142 |
| `.symtab` | differs: 112832 bytes, want 112832; 5974 of 7052 symbols equal, 1078 more but for the number in the name, 0 ours only, 0 the base's only; 1762 in another place |
| `main` | equal |
| `.relmain` | differs: 366160 bytes, want 366160; 45770 of 45770 equal in offset, type and address; 0 out of order |
| `heap` | equal |
| `.debug` | differs: 3077898 bytes, want 3077898; 209 of 209 source files in the base's order, by the developer's paths; 209 files with the base's types and variables, 21 in its order; functions: 0 differ in names or types, 0 in order, 0 in places |
| `.line` | equal; of 2653 tables 2653 equal, 0 up to one offset |
| `.comment` | equal |
| `.reginfo` | equal |

## By source file (209)

| source | .debug | ± | .line | ± | types | arrays | variables | names | order | places | sequence | lines | numbers |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| fslib/lib/FsFont.c | 14519 | +0 | 6454 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 28 / 0 / 0 | 0 |
| fslib/lib/FsFontDraw.c | 16165 | +0 | 5256 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 17 / 0 / 0 | 0 |
| fslib/lib/FsFontRect.c | 597 | +0 | 58 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | yes | 1 / 0 / 0 | 0 |
| fslib/lib/FsFontReplace.c | 928 | +0 | 658 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | yes | 1 / 0 / 0 | 0 |
| fslib/lib/fslibhit.c | 2201 | +0 | 118 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 1 / 0 / 0 | 0 |
| fslib/lib/fslibmc.c | 12640 | +0 | 18132 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 29 / 0 / 0 | 16 |
| fslib/lib/fslibpa2.c | 7167 | +0 | 3346 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 12 / 0 / 0 | 0 |
| fslib/lib/fslibscr.c | 8945 | +0 | 3708 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 21 / 0 / 0 | 9 |
| fslib/lib/fslibsd.c | 7190 | +0 | 1414 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 13 / 0 / 0 | 1 |
| fslib/lib/fslibsdsynth.c | 19498 | +0 | 9110 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 40 / 0 / 0 | 4 |
| fslib/lib/fslibvu0.c | 2231 | +0 | 824 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | yes | 8 / 0 / 0 | 0 |
| fslib/lib/fsspummng.c | 2317 | +0 | 1460 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 5 / 0 / 0 | 0 |
| fslib/lib/hit_basic.c | 819 | +0 | 218 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | yes | 1 / 0 / 0 | 0 |
| fslib/lib/hit_calc.c | 852 | +0 | 154 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | yes | 3 / 0 / 0 | 0 |
| fslib/lib/hit_info.c | 531 | +0 | 88 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | yes | 1 / 0 / 0 | 0 |
| lib/libaio.c | 4331 | +0 | 1182 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 4 / 0 / 0 | 4 |
| src/AniFile.c | 5585 | +0 | 764 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 8 / 0 / 0 | 0 |
| src/Anim.c | 33984 | +0 | 5158 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 31 / 0 / 0 | 2 |
| src/Binder.c | 4725 | +0 | 1046 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 7 / 0 / 0 | 6 |
| src/Blast.c | 22264 | +0 | 1520 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 5 / 0 / 0 | 0 |
| src/Camera.c | 33455 | +0 | 5240 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 35 / 0 / 0 | 4 |
| src/Cdvd.c | 3613 | +0 | 1574 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 8 / 0 / 0 | 7 |
| src/CharHit.c | 7529 | +0 | 902 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 4 / 0 / 0 | 0 |
| src/ClothSimulator.c | 13384 | +0 | 868 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 11 / 0 / 0 | 0 |
| src/Damage.c | 20006 | +0 | 1090 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 5 / 0 / 0 | 0 |
| src/Debug.c | 4085 | +0 | 1196 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 2 / 0 / 0 | 3 |
| src/DepthAlpha.c | 12452 | +0 | 2382 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 4 / 0 / 0 | 4 |
| src/Dizzy.c | 28053 | +0 | 7470 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 15 / 0 / 0 | 4 |
| src/Drama.c | 25231 | +0 | 4678 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 16 / 0 / 0 | 8 |
| src/Draw.c | 48346 | +0 | 12698 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 31 / 0 / 0 | 24 |
| src/DrawOT.c | 18847 | +0 | 1406 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 7 / 0 / 0 | 0 |
| src/Dss.c | 26800 | +0 | 2700 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 10 / 0 / 0 | 3 |
| src/E003Act.c | 19981 | +0 | 1050 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 5 / 0 / 0 | 0 |
| src/E003Thk.c | 17571 | +0 | 976 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 7 / 0 / 0 | 0 |
| src/E011Act.c | 19981 | +0 | 1050 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 5 / 0 / 0 | 0 |
| src/E011Thk.c | 17571 | +0 | 976 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 7 / 0 / 0 | 0 |
| src/E016Act.c | 12361 | +0 | 558 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 6 / 0 / 0 | 0 |
| src/E016Thk.c | 12276 | +0 | 646 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 7 / 0 / 0 | 0 |
| src/E022Act.c | 27237 | +0 | 1808 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 6 / 0 / 0 | 0 |
| src/E022Thk.c | 14850 | +0 | 1308 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 6 / 0 / 0 | 0 |
| src/E023Act.c | 230 | +0 | 28 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | yes | 1 / 0 / 0 | 0 |
| src/E028Act.c | 230 | +0 | 28 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | yes | 1 / 0 / 0 | 0 |
| src/E031Act.c | 10351 | +0 | 38 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 1 / 0 / 0 | 0 |
| src/E032Act.c | 16779 | +0 | 694 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 3 / 0 / 0 | 2 |
| src/E032Thk.c | 11849 | +0 | 420 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 5 / 0 / 0 | 0 |
| src/E033Act.c | 13596 | +0 | 214 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 3 / 0 / 0 | 0 |
| src/E034Act.c | 16008 | +0 | 396 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 2 / 0 / 0 | 1 |
| src/E034Thk.c | 11191 | +0 | 184 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 3 / 0 / 0 | 0 |
| src/E035Act.c | 16549 | +0 | 624 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 3 / 0 / 0 | 2 |
| src/E035Thk.c | 11191 | +0 | 244 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 3 / 0 / 0 | 0 |
| src/E036Act.c | 230 | +0 | 28 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | yes | 1 / 0 / 0 | 0 |
| src/E037Act.c | 230 | +0 | 28 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | yes | 1 / 0 / 0 | 0 |
| src/E041Act.c | 13596 | +0 | 214 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 3 / 0 / 0 | 0 |
| src/E042Act.c | 19665 | +0 | 792 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 4 / 0 / 0 | 0 |
| src/E044Act.c | 12108 | +0 | 702 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 4 / 0 / 0 | 1 |
| src/Ene.c | 28974 | +0 | 6666 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 27 / 0 / 0 | 2 |
| src/EneAct.c | 29074 | +0 | 5610 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 25 / 0 / 0 | 0 |
| src/EneDamage.c | 17928 | +0 | 2596 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 7 / 0 / 0 | 4 |
| src/EneThk.c | 23362 | +0 | 3342 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 19 / 0 / 0 | 0 |
| src/EtcEvent.c | 13017 | +0 | 932 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 4 / 0 / 0 | 8 |
| src/Event.c | 10777 | +0 | 962 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 9 / 0 / 0 | 0 |
| src/Event0001.c | 8762 | +0 | 472 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 4 / 0 / 0 | 2 |
| src/Event0002.c | 12518 | +0 | 1358 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 6 / 0 / 0 | 1 |
| src/Event0006.c | 18449 | +0 | 2186 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 7 / 0 / 0 | 3 |
| src/Event0008.c | 9891 | +0 | 1038 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 6 / 0 / 0 | 5 |
| src/Event0009.c | 8166 | +0 | 196 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 2 / 0 / 0 | 0 |
| src/Event0010.c | 17764 | +0 | 3226 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 12 / 0 / 0 | 6 |
| src/Event0031.c | 14697 | +0 | 1936 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 7 / 0 / 0 | 3 |
| src/Event0032.c | 8864 | +0 | 682 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 4 / 0 / 0 | 4 |
| src/Event0033.c | 8820 | +0 | 924 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 3 / 0 / 0 | 1 |
| src/Event0034.c | 13392 | +0 | 864 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 3 / 0 / 0 | 0 |
| src/Event0035.c | 10896 | +0 | 1792 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 9 / 0 / 0 | 0 |
| src/Event0040.c | 9018 | +0 | 1232 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 4 / 0 / 0 | 0 |
| src/Event0041.c | 8711 | +0 | 604 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 3 / 0 / 0 | 2 |
| src/Event0051.c | 13488 | +0 | 2602 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 9 / 0 / 0 | 2 |
| src/Event0083.c | 11481 | +0 | 474 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 3 / 0 / 0 | 0 |
| src/Event0085.c | 8533 | +0 | 564 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 3 / 0 / 0 | 0 |
| src/Fade.c | 6951 | +0 | 2770 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 10 / 0 / 0 | 2 |
| src/File.c | 9390 | +0 | 1292 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 9 / 0 / 0 | 2 |
| src/Filter.c | 32895 | +0 | 16956 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 27 / 0 / 0 | 10 |
| src/Font.c | 11124 | +0 | 2398 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 11 / 0 / 0 | 8 |
| src/FrontEnd/FrontEnd_Card.c | 21892 | +0 | 6218 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 21 / 0 / 0 | 28 |
| src/FsMsg.c | 1074 | +0 | 218 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | yes | 1 / 0 / 0 | 0 |
| src/Game.c | 25636 | +0 | 2846 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 7 / 0 / 0 | 3 |
| src/Hmd.c | 26798 | +0 | 5730 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 15 / 0 / 0 | 0 |
| src/ItemMng.c | 18508 | +0 | 3000 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 25 / 0 / 0 | 137 |
| src/KuonMsg.c | 10145 | +0 | 1468 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 16 / 0 / 0 | 18 |
| src/Light.c | 2775 | +0 | 270 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 5 / 0 / 0 | 0 |
| src/List.c | 3444 | +0 | 1470 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 5 / 0 / 0 | 2 |
| src/Load.c | 10974 | +0 | 2276 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 12 / 0 / 0 | 7 |
| src/MCIconData.c | 500 | +0 | 76 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | yes | 2 / 0 / 0 | 0 |
| src/Main.c | 6075 | +0 | 1814 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 13 / 0 / 0 | 19 |
| src/Map.c | 36710 | +0 | 11604 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 28 / 0 / 0 | 26 |
| src/MathUtil.c | 4849 | +0 | 2056 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 12 / 0 / 0 | 0 |
| src/MdlLink.c | 1015 | +0 | 126 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | yes | 2 / 0 / 0 | 0 |
| src/Memory.c | 4682 | +0 | 1356 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 7 / 0 / 0 | 0 |
| src/MemoryCard.c | 23943 | +0 | 6730 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 20 / 0 / 0 | 7 |
| src/Mi2.c | 2152 | +0 | 138 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 1 / 0 / 0 | 0 |
| src/Mic.c | 3911 | +0 | 198 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 1 / 0 / 0 | 0 |
| src/MiniGame/GameFunc.c | 18022 | +0 | 7102 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 44 / 0 / 0 | 110 |
| src/MiniGame/MGAnime.c | 17591 | +0 | 8076 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 22 / 0 / 0 | 2 |
| src/MiniGame/MGFont.c | 1324 | +0 | 244 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 3 / 0 / 0 | 0 |
| src/MiniGame/MGInit.c | 30804 | +0 | 7002 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 44 / 0 / 0 | 3 |
| src/MiniGame/MGLoad.c | 6053 | +0 | 490 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 5 / 0 / 0 | 9 |
| src/MiniGame/MGPad.c | 36115 | +0 | 19218 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 71 / 0 / 0 | 0 |
| src/MiniGame/MGSprite.c | 5844 | +0 | 1414 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 3 / 0 / 0 | 0 |
| src/MiniGame/MiniGame.c | 21142 | +0 | 1872 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 9 / 0 / 0 | 1 |
| src/MiniGame/TMKSpriteInit.c | 14191 | +0 | 8828 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 31 / 0 / 0 | 46 |
| src/MiniGame/sgh/sgh.c | 670 | +0 | 38 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | yes | 1 / 0 / 0 | 0 |
| src/MiniGame/sgh/sghDice.c | 10633 | +0 | 2436 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 12 / 0 / 0 | 4 |
| src/MiniGame/sgh/sghDraw.c | 7032 | +0 | 494 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 3 / 0 / 0 | 0 |
| src/MiniGame/sgh/sghEne.c | 746 | +0 | 238 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 1 / 0 / 0 | 0 |
| src/MiniGame/sgh/sghEneThk.c | 9763 | +0 | 4672 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 19 / 0 / 0 | 0 |
| src/MiniGame/sgh/sghKoma.c | 11130 | +0 | 5370 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 10 / 0 / 0 | 0 |
| src/MiniGame/sgh/sghMain.c | 11064 | +0 | 328 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 1 / 0 / 0 | 0 |
| src/MiniGame/sgh/sghMap.c | 2626 | +0 | 1600 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 5 / 0 / 0 | 2 |
| src/MiniGame/sgh/sghMarker.c | 7623 | +0 | 632 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 4 / 0 / 0 | 0 |
| src/MiniGame/sgh/sghMode.c | 14395 | +0 | 3694 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 18 / 0 / 0 | 1 |
| src/MiniGame/sgh/sghMsg.c | 6500 | +0 | 1804 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 13 / 0 / 0 | 11 |
| src/MiniGame/sgh/sghPad.c | 12786 | +0 | 2662 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 14 / 0 / 0 | 0 |
| src/MiniGame/sgh/sghSprite.c | 6572 | +0 | 822 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 4 / 0 / 0 | 3 |
| src/MiniGame/sgh/sghTime.c | 528 | +0 | 56 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | yes | 2 / 0 / 0 | 0 |
| src/Mirror.c | 30068 | +0 | 3566 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 7 / 0 / 0 | 1 |
| src/Miz.c | 8761 | +0 | 178 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 1 / 0 / 0 | 0 |
| src/Model.c | 34100 | +0 | 4638 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 21 / 0 / 0 | 5 |
| src/MovePath.c | 8287 | +0 | 1078 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 6 / 0 / 0 | 0 |
| src/Movie.c | 5337 | +0 | 384 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 3 / 0 / 0 | 17 |
| src/Msg.c | 12762 | +0 | 3012 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 9 / 0 / 0 | 4 |
| src/MsgFile.c | 5387 | +0 | 984 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 8 / 0 / 0 | 3 |
| src/MultiStm.c | 1483 | +0 | 504 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | yes | 3 / 0 / 0 | 0 |
| src/My.c | 46343 | +0 | 9298 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 51 / 0 / 0 | 11 |
| src/MyAct.c | 31465 | +0 | 9678 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 31 / 0 / 0 | 2 |
| src/MyDamage.c | 17847 | +0 | 1062 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 4 / 0 / 0 | 0 |
| src/MyThk.c | 33272 | +0 | 3826 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 12 / 0 / 0 | 3 |
| src/Object.c | 24460 | +0 | 7566 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 27 / 0 / 0 | 2 |
| src/P004Act.c | 13074 | +0 | 792 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 4 / 0 / 0 | 0 |
| src/P004Thk.c | 11711 | +0 | 412 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 4 / 0 / 0 | 6 |
| src/P006Thk.c | 10757 | +0 | 176 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 2 / 0 / 0 | 0 |
| src/P007Act.c | 14019 | +0 | 332 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 4 / 0 / 0 | 0 |
| src/P007Thk.c | 10757 | +0 | 86 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 2 / 0 / 0 | 0 |
| src/P008Act.c | 13576 | +0 | 466 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 2 / 0 / 0 | 1 |
| src/P018Act.c | 15650 | +0 | 964 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 8 / 0 / 0 | 0 |
| src/P018Thk.c | 10757 | +0 | 96 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 2 / 0 / 0 | 0 |
| src/P019Act.c | 15290 | +0 | 926 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 7 / 0 / 0 | 0 |
| src/P019Thk.c | 11154 | +0 | 274 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 3 / 0 / 0 | 0 |
| src/P020Act.c | 14438 | +0 | 794 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 3 / 0 / 0 | 0 |
| src/P025Act.c | 14134 | +0 | 1018 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 6 / 0 / 0 | 0 |
| src/P025Thk.c | 11616 | +0 | 432 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 4 / 0 / 0 | 0 |
| src/P027Act.c | 13235 | +0 | 256 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 2 / 0 / 0 | 0 |
| src/P027Thk.c | 13553 | +0 | 814 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 3 / 0 / 0 | 0 |
| src/P030Act.c | 17834 | +0 | 798 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 6 / 0 / 0 | 0 |
| src/P030Thk.c | 10623 | +0 | 66 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 2 / 0 / 0 | 0 |
| src/P036Act.c | 13751 | +0 | 284 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 3 / 0 / 0 | 0 |
| src/Pad.c | 8271 | +0 | 2612 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 14 / 0 / 0 | 1 |
| src/Param.c | 3069 | +0 | 86 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | yes | 2 / 0 / 0 | 1 |
| src/Peep.c | 26990 | +0 | 5488 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 16 / 0 / 0 | 4 |
| src/PointLight.c | 20296 | +0 | 1396 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 12 / 0 / 0 | 0 |
| src/Riddle.c | 36372 | +0 | 9338 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 21 / 0 / 0 | 6 |
| src/Rta.c | 15029 | +0 | 4990 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 15 / 0 / 0 | 8 |
| src/SandEffect.c | 6337 | +0 | 56 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 2 / 0 / 0 | 0 |
| src/Scene.c | 13077 | +0 | 1864 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 13 / 0 / 0 | 3 |
| src/Script.c | 57496 | +0 | 11848 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 121 / 0 / 0 | 7 |
| src/Shadow.c | 38176 | +0 | 9294 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 18 / 0 / 0 | 3 |
| src/ShadowVolume.c | 27601 | +0 | 854 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 3 / 0 / 0 | 0 |
| src/Sound/Sec.c | 5476 | +0 | 1082 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 9 / 0 / 0 | 11 |
| src/Sound/Snd.c | 16882 | +0 | 2500 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 15 / 0 / 0 | 2 |
| src/Sound/SndReverb.c | 4549 | +0 | 660 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 5 / 0 / 0 | 0 |
| src/Sound/SndSq.c | 7728 | +0 | 2316 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 12 / 0 / 0 | 1 |
| src/Sound/SndVoice.c | 21009 | +0 | 4588 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 21 / 0 / 0 | 3 |
| src/Sound/VagStm.c | 28633 | +0 | 4718 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 21 / 0 / 0 | 8 |
| src/Spirit.c | 929 | +0 | 232 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | yes | 4 / 0 / 0 | 0 |
| src/Sprite.c | 13273 | +0 | 3120 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 5 / 0 / 0 | 1 |
| src/String.c | 1127 | +0 | 304 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | yes | 3 / 0 / 0 | 1 |
| src/Tex.c | 14625 | +0 | 2784 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 18 / 0 / 0 | 4 |
| src/TexEffect.c | 26905 | +0 | 6476 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 17 / 0 / 0 | 8 |
| src/Title.c | 30702 | +0 | 17560 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 15 / 0 / 0 | 41 |
| src/TmpMenu.c | 4538 | +0 | 740 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 5 / 0 / 0 | 1 |
| src/Vmd.c | 19180 | +0 | 5544 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 8 / 0 / 0 | 4 |
| src/Vram.c | 10669 | +0 | 1086 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 7 / 0 / 0 | 0 |
| src/Vu1.c | 4102 | +0 | 504 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 3 / 0 / 0 | 0 |
| src/menu/KnMenuModel.c | 32715 | +0 | 8312 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 14 / 0 / 0 | 55 |
| src/menu/KnMenuWind.c | 6362 | +0 | 940 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 5 / 0 / 0 | 0 |
| src/menu/KuonMenu.c | 29553 | +0 | 3032 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 24 / 0 / 0 | 2 |
| src/menu/Menu.c | 15100 | +0 | 2066 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 12 / 0 / 0 | 2 |
| src/menu/MenuCtrl.c | 22831 | +0 | 4800 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 10 / 0 / 0 | 5 |
| src/menu/MenuItem.c | 18222 | +0 | 6514 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 8 / 0 / 0 | 11 |
| src/menu/MenuTD.c | 11132 | +0 | 2862 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 9 / 0 / 0 | 7 |
| src/menu/menu_util.c | 103970 | +0 | 36494 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 308 / 0 / 0 | 89 |
| src/msg_util.c | 14125 | +0 | 980 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 5 / 0 / 0 | 2 |
| src/rta_util.c | 6162 | +0 | 236 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 2 / 0 / 0 | 0 |
| src/sfx/PtclMng.c | 65181 | +0 | 23864 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 63 / 0 / 0 | 11 |
| src/sfx/Sfx.c | 25402 | +0 | 2562 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 29 / 0 / 0 | 2 |
| src/sfx/SfxBugs.c | 12571 | +0 | 1976 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 7 / 0 / 0 | 3 |
| src/sfx/SfxCommon.c | 32475 | +0 | 6404 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 38 / 0 / 0 | 1 |
| src/sfx/SfxDebug_TmrGraph.c | 1094 | +0 | 184 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | yes | 3 / 0 / 0 | 0 |
| src/sfx/SfxDomanString.c | 20073 | +0 | 2126 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 7 / 0 / 0 | 14 |
| src/sfx/SfxDraw.c | 23812 | +0 | 12558 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 26 / 0 / 0 | 6 |
| src/sfx/SfxFileIO.c | 5563 | +0 | 1102 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 9 / 0 / 0 | 21 |
| src/sfx/SfxFlicker.c | 16738 | +0 | 5282 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 14 / 0 / 0 | 5 |
| src/sfx/SfxFog.c | 13003 | +0 | 908 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 6 / 0 / 0 | 5 |
| src/sfx/SfxFormat.c | 13289 | +0 | 1422 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 29 / 0 / 0 | 0 |
| src/sfx/SfxMng.c | 50023 | +0 | 17220 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 65 / 0 / 0 | 15 |
| src/sfx/SfxModel.c | 11391 | +0 | 2428 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 16 / 0 / 0 | 0 |
| src/sfx/SfxPLight.c | 8691 | +0 | 2550 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 15 / 0 / 0 | 3 |
| src/sfx/SfxPostEffect.c | 2505 | +0 | 1198 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 6 / 0 / 0 | 0 |
| src/sfx/SfxScriptIF.c | 2175 | +0 | 464 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 3 / 0 / 0 | 2 |
| src/sfx/SfxTracer.c | 18968 | +0 | 3158 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 11 / 0 / 0 | 4 |
| src/sfx/StaticList.c | 3239 | +0 | 1162 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | yes | 9 / 0 / 0 | 0 |
| src/util.c | 2887 | +0 | 562 | +0 | 0 | +0 | 0 | 0 | 0 | 0 | no | 9 / 0 / 0 | 2 |

## Where the compiler counted another text (222 of 940 intervals)

An interval lies between two numbered symbols of a file. `by` is what the compiler counted for the base
less what it counted for ours; `lines` are our lines between the two (`+`: and the code made behind them;
`code`: that alone). Which construct it was the number does not say, so these are sites and not text.

| source | lines | by | functions |
|---|---|---:|---|
| fslib/lib/fslibmc.c | 654-1265 | +11 | fsmc_DataWriteFunc, fsmc_DataReadFunc |
| fslib/lib/fslibmc.c | 1268-1809 | +5 | fsmc_DataReadFunc, fsmc_IconWriteFunc |
| fslib/lib/fslibmc.c | 2148-2504 | +2 | fsmc_IconWriteFileFunc, fsmc_IconReadFunc |
| fslib/lib/fslibmc.c | 2504-3843+ | +245 | text of 18 functions from fsmc_IconReadFunc on, code of the last 5 to fsmc_FuncCheck |
| fslib/lib/fslibmc.c | code | +53 | 25 functions, fsmc_FuncCheck to _fsmc_GetInfo |
| fslib/lib/fslibscr.c | code | +6 | GetGameValue, GetValueData, CalculateProc, SCR_IfCheck |
| fslib/lib/fslibsdsynth.c | 3686-3944 | +59 | 12 functions, fssdsynthPackSeStreamSurroundOn to fssdsynthCheckSqEosAll |
| fslib/lib/fslibsdsynth.c | 3944-4016+ | +414 | text of 3 functions from fssdsynthCheckSqEosAll on, code of the last 33 to fssdsynthTransBankStatus |
| lib/libaio.c | 470-503+ | +1 | text of 1 functions from AioInit on, code of the last 2 to threadmain |
| src/Anim.c | 141-1341+ | +312 | text of 27 functions from InitAnimCtrl on, code of the last 27 to InitAnimCtrl |
| src/Binder.c | 164-170 | +1 | SetAllBindInfo |
| src/Binder.c | 170-275 | +25 | SetAllBindInfo, GetAllBindInfo |
| src/Binder.c | 278-289+ | -38 | text of 1 functions from GetAllBindInfo on, code of the last 2 to SetAllBindInfo |
| src/Binder.c | code | +116 | SetAllBindInfo |
| src/Camera.c | 107-319 | +6 | 6 functions, InitCamera to UpdateCamera |
| src/Camera.c | 319-1444+ | +150 | text of 28 functions from UpdateCamera on, code of the last 9 to SetCamReverb |
| src/Cdvd.c | 119-290 | +1 | CdvdRead, CdvdAsyncProc, CdvdBackReadProc, CdvdAsync |
| src/Cdvd.c | 290-474+ | +22 | text of 2 functions from CdvdAsync on, code of the last 6 to MakeCdvdSearchPath |
| src/Cdvd.c | code | +5 | between CdvdAsync and MakeCdvdSearchPath |
| src/Cdvd.c | code | +4 | CdvdAsync, CdvdBackReadProc, CdvdAsyncProc |
| src/Cdvd.c | code | +6 | CdvdAsyncProc, CdvdRead, MakeCdvdSearchPath, MakeCdvdReadPath |
| src/Debug.c | 208-331+ | +16 | text of 1 functions from LoadDebugParam on, code of the last 1 to LoadDebugParam |
| src/DepthAlpha.c | 357-439+ | +1 | text of 1 functions from DrawBlurTexture on, code of the last 3 to MakeDepthAlphaTexture |
| src/Dizzy.c | code | +217 | 6 functions, DrawGameOverTexture to MakeCircleFrameTexture |
| src/Drama.c | 207-261 | +2 | SetDramaData |
| src/Drama.c | 261-645 | +2 | 6 functions, SetDramaData to PlayDramaEtcCtrl |
| src/Drama.c | 693-765 | +6 | PlayDramaEtcCtrl |
| src/Drama.c | 765-1070+ | +11 | text of 8 functions from PlayDramaEtcCtrl on, code of the last 8 to PlayDramaEtcCtrl |
| src/Drama.c | code | +4 | PlayDramaEtcCtrl, PlayDramaFrameData, PlayDrama, FreeDramaMdlMng, FreeDramaData |
| src/Draw.c | 320-402 | +7 | InitLightMat, SetFog, DrawCalcView, DrawClearImage |
| src/Draw.c | 402-1578 | +22 | 11 functions, DrawClearImage to SetDirLightPacket |
| src/Draw.c | 1578-1913 | +2 | 6 functions, SetDirLightPacket to SetMatrixPacket |
| src/Draw.c | 1944-2265 | +135 | SetMatrixPacket, CheckDrawModel, SetAmbientColor, GetAmbientColor, CheckPointInBoundBox |
| src/Draw.c | 2268-2376+ | +31 | text of 4 functions from CheckPointInBoundBox on, code of the last 2 to CheckDramaDrawModel |
| src/Draw.c | code | +116 | 6 functions, CheckDramaDrawModel to CheckDrawModel |
| src/Draw.c | code | +17 | 17 functions, CheckDrawModel to DrawClearImage |
| src/Dss.c | code | +3 | DssPlayFlg, DssPlaySnd, DssPlaySfx |
| src/Ene.c | 887-1125 | +15 | 9 functions, EneDeadProc to ApplyEneSave |
| src/EneDamage.c | 186-379 | +11 | SetEneDamageProc, CalcEneDamage, GetEneDamageAnim, EneLifeCutProc |
| src/EneDamage.c | 379-509+ | +23 | text of 2 functions from EneLifeCutProc on, code of the last 1 to SetChainDamage |
| src/EtcEvent.c | 219-239 | +1 | EtcEventMng_EneExtGeneEvent_Start_Room |
| src/EtcEvent.c | 242-258 | +1 | EtcEventMng_EneExtGeneEvent_Start_Room, EtcEventMng_EneExtGeneEvent_Start_Corpse |
| src/EtcEvent.c | 261-321+ | +14 | text of 3 functions from EtcEventMng_EneExtGeneEvent_Start_Corpse on, code of the last 4 to EtcEventMng_EneExtGeneEvent_Start_Room |
| src/Event0006.c | 147-295 | +3 | PlayS0006Event000, InitS0006Event001, PlayS0006Event001 |
| src/Event0010.c | 201-386 | +3 | 6 functions, PlayS0010Event000 to PlayS0010Event002 |
| src/Event0010.c | 401-491 | +2 | PlayS0010Event002, InitS0010Event003, PlayS0010Event003 |
| src/Event0031.c | 275-337+ | +2 | text of 2 functions from PlayS0031Event001 on, code of the last 2 to PlayS0031Event001 |
| src/Event0051.c | 176-202 | +1 | PlayS0051Event000 |
| src/File.c | code | +1 | 8 functions, AfterFileReadFunc to ReadRootPath |
| src/Filter.c | 449-1660 | +97 | 13 functions, BlendFrameFilter to DrawGlareFilter |
| src/Filter.c | 1660-1974 | +2 | DrawGlareFilter, DrawBilinerFilter, DrawFrameFilter |
| src/Filter.c | 1974-2279 | +3 | DrawFrameFilter, DrawBrightnessFilter, CopyFrameBuffer |
| src/Filter.c | 2763-2882+ | +1 | text of 1 functions from DrawTVEffect on, code of the last 1 to DrawTVEffect |
| src/Font.c | 88-301 | +10 | FontInit, MakeFontTexPacket, FontDrawBegin, FontDrawEnd |
| src/Font.c | 301-547 | +23 | 8 functions, FontDrawEnd to TransFontTex |
| src/Font.c | 547-569+ | +26 | text of 1 functions from TransFontTex on, code of the last 8 to FontDrawEnd |
| src/Font.c | code | +4 | FontDrawEnd, FontDrawBegin, MakeFontTexPacket |
| src/Font.c | code | +4 | MakeFontTexPacket, FontInit |
| src/FrontEnd/FrontEnd_Card.c | 462-697 | +1 | 10 functions, _Draw to _CardFuncs_Draw_Blood |
| src/FrontEnd/FrontEnd_Card.c | 817-848 | +2 | _CardFuncs_Draw_Vanish, _CardFuncs_Draw_Reload |
| src/FrontEnd/FrontEnd_Card.c | 902-910 | +1 | _CardFuncs_Draw_CrossFade |
| src/FrontEnd/FrontEnd_Card.c | 910-997+ | -9 | text of 4 functions from _CardFuncs_Draw_CrossFade on, code of the last 17 to _Action |
| src/Game.c | 856-880+ | +13 | text of 1 functions from DrawGamePause on, code of the last 5 to LoadGameTexture |
| src/ItemMng.c | 767-914 | +1 | 22 functions, ItemMng_CallBack_FinishLoadFile_ItemList to _InitSequenceData |
| src/ItemMng.c | 961-1008 | +4 | _InitSequenceData |
| src/ItemMng.c | 1055-1111 | +4 | _InitSequenceData |
| src/ItemMng.c | 1136-1151+ | +84 | text of 1 functions from _InitSequenceData on, code of the last 18 to ItemMng_GetItemTex |
| src/List.c | 106-585+ | +77 | text of 5 functions from ListMng_Init on, code of the last 5 to ListMng_Init |
| src/Load.c | 280-938 | +44 | 9 functions, LoadPrevTitleLoop to DrawLoading |
| src/Load.c | code | +2 | DrawLoading, LoadingLoop, FreeLoadingTexture, LoadLoadingTexture |
| src/Map.c | code | +1 | 6 functions, CheckLookAtEvent to SetMapSeData |
| src/Map.c | code | +4 | SetMapSeData, SetMapSfxData |
| src/Map.c | code | +205 | SetMapSfxData, CheckAutoEvent |
| src/Map.c | code | +11 | CheckMapEventData, SetMapEventData, GetMdlInfoStart |
| src/Map.c | code | +75 | GetMapPartsInfo, FreeMapData, SetMapModel, ReadMapMdlFile |
| src/MemoryCard.c | code | +6 | MCProcSaveHeader, MCProcSaveData |
| src/MiniGame/GameFunc.c | 301-338 | +8 | MGMainMenuText, MGOrderPlayerText0 |
| src/MiniGame/GameFunc.c | 864-891 | +2 | MGDiceThrowPlayer1, MGChoisePiecePlayer |
| src/MiniGame/GameFunc.c | 892-929 | +2 | MGChoisePiecePlayer, MGChoiseDiePlayer |
| src/MiniGame/GameFunc.c | 930-968 | +2 | MGChoiseDiePlayer, MGDiceThrowCPU |
| src/MiniGame/GameFunc.c | 969-1036 | +14 | MGDiceThrowCPU, MGViewResult |
| src/MiniGame/GameFunc.c | 1039-1182 | +26 | MGViewResult, MGComplsionText |
| src/MiniGame/GameFunc.c | 1186-1270 | +9 | MGComplsionText, MGTutorialText1View |
| src/MiniGame/GameFunc.c | 1355-1384 | +2 | MGTutorialThrowText, MGTutorialThrowNowText, MGTutorialChoisePiece |
| src/MiniGame/GameFunc.c | 1445-1660 | +68 | MGTutorialOnmoreText, MG2PModeOrderPlayerText0 |
| src/MiniGame/GameFunc.c | 2164-2191 | +2 | MG2PMode1PDiceThrowPlayer1, MG2PMode1PChoisePiecePlayer |
| src/MiniGame/GameFunc.c | 2192-2229 | +2 | MG2PMode1PChoisePiecePlayer, MG2PMode1PChoiseDiePlayer |
| src/MiniGame/GameFunc.c | 2230-2268 | +2 | MG2PMode1PChoiseDiePlayer, MG2PMode2PDiceThrowPlayer |
| src/MiniGame/GameFunc.c | 2269-2305 | +2 | MG2PMode2PDiceThrowPlayer, MG2PMode2PDiceThrowPlayer1 |
| src/MiniGame/GameFunc.c | 2306-2333 | +2 | MG2PMode2PDiceThrowPlayer1, MG2PMode2PChoisePiecePlayer |
| src/MiniGame/GameFunc.c | 2334-2369 | +2 | MG2PMode2PChoisePiecePlayer, MG2PMode2PChoiseDiePlayer |
| src/MiniGame/GameFunc.c | 2370-2435 | +7 | MG2PMode2PChoiseDiePlayer, MG2PModeViewResult |
| src/MiniGame/GameFunc.c | 2438-2519+ | +103 | text of 1 functions from MG2PModeViewResult on, code of the last 10 to MG2PModeOrderLastView |
| src/MiniGame/GameFunc.c | code | +158 | 21 functions, MG2PMode1POrderPlayerText3 to MGOrderLastView |
| src/MiniGame/MGAnime.c | 606-1251+ | +44 | text of 11 functions from MGGetDieNum on, code of the last 10 to MGSetDieOneNum |
| src/MiniGame/TMKSpriteInit.c | 4380-4587 | +31 | MGTopMenuChoise, MGTMKMenuChoise |
| src/MiniGame/TMKSpriteInit.c | 4806-4929 | +19 | MGInitSpriteForTopMenu, MGInitSpriteForTMKMenu |
| src/MiniGame/sgh/sghDice.c | 452-518+ | +1 | text of 1 functions from __sghDice_AnimeCast on, code of the last 3 to sghDice_SetMdlSpots |
| src/Model.c | 365-666 | +19 | between SetMdlBndFile and SetMdlMng |
| src/Model.c | 682-1079 | +47 | 17 functions, SetMdlBndFile to SetDummyPolyData |
| src/Model.c | 1079-1155+ | +22 | text of 3 functions from SetDummyPolyData on, code of the last 16 to SetMdlMng |
| src/Movie.c | 60-85 | +3 | SetKuonMovie |
| src/Movie.c | 85-301+ | +32 | text of 2 functions from SetKuonMovie on, code of the last 2 to SetKuonMovie |
| src/Msg.c | 132-707 | +28 | MsgMng_Alloc, MsgMng_Update, MsgMng_Draw |
| src/Msg.c | 707-978+ | +58 | text of 5 functions from MsgMng_Draw on, code of the last 6 to MsgMng_Update |
| src/Msg.c | code | +2 | MsgMng_Update, MsgMng_Alloc |
| src/MsgFile.c | 106-373+ | +19 | text of 7 functions from MsgFileMng_Alloc on, code of the last 7 to MsgFileMng_Alloc |
| src/My.c | 1228-1271 | +1 | SetMyLumpOn, SetMyLumpOff, UpdateMyLump |
| src/My.c | 1271-1536 | +22 | 10 functions, UpdateMyLump to UpdateMyHead |
| src/My.c | 1538-1722 | +13 | UpdateMyHead, CheckMyHeadUpdate, SetMyDizzy, CheckMyDash, SetMyMukadeMode |
| src/My.c | 1723-1954+ | +39 | text of 9 functions from SetMyMukadeMode on, code of the last 41 to SetMyEquip |
| src/My.c | code | +25 | 11 functions, SetMyEquip to ReadMyMdl |
| src/MyAct.c | 1307-1460 | +1 | SetMyAttackAction, SetMySfxSpirit |
| src/MyThk.c | 602-849+ | +26 | text of 4 functions from CheckMyCrouchState on, code of the last 4 to CheckMyCrouchState |
| src/MyThk.c | code | +61 | 6 functions, CheckMyCrouchState to MyThkPad |
| src/Object.c | 554-1277+ | +28 | text of 19 functions from CheckDoorSeal on, code of the last 15 to ObjPrmProcFunc_BigMonkey |
| src/Peep.c | 551-788+ | +2 | text of 8 functions from InitPeep23_3 on, code of the last 1 to DrawPeepManual |
| src/Riddle.c | 206-725 | +12 | 12 functions, SetRiddleData to PlayRiddle002 |
| src/Riddle.c | 725-966 | +2 | PlayRiddle002, Riddle002CheckMsg, InitRiddle003 |
| src/Riddle.c | 1043-1260+ | +28 | text of 5 functions from InitRiddle003 on, code of the last 20 to StartRiddleModeFunc |
| src/Rta.c | 28-555 | +77 | 6 functions, RtaMngMakeRtaData to RtaMngUpdate_CalcRta |
| src/Rta.c | 556-825 | +15 | RtaMngUpdate_CalcRta |
| src/Rta.c | 859-1425+ | +46 | text of 6 functions from RtaMngUpdate_CalcRta on, code of the last 1 to Rta_BndReadEndCallBack |
| src/Rta.c | code | +126 | 12 functions, Rta_BndReadEndCallBack to RtaMngInit |
| src/Scene.c | code | +72 | SetMapMdlFile, SetSceneBndFile, FreeSceneData, LoadSceneData |
| src/Script.c | 1739-1907 | +3 | 9 functions, SCR_GenerateSfx to SCR_FadeInScreen |
| src/Script.c | 1955-2151 | +8 | 13 functions, SCR_FadeOutSceneLoad to SCR_SetObjPointLightOn_Ex |
| src/Script.c | 2151-2664+ | +43 | text of 30 functions from SCR_SetObjPointLightOn_Ex on, code of the last 49 to SCR_PlayVagStm |
| src/Shadow.c | 1196-1472 | +8 | MakeBilinerTexture, DrawDropShadowModel |
| src/Shadow.c | 1472-1755 | +10 | DrawDropShadowModel, DrawDropShadowObject, SetShadowTexMatrixPacket |
| src/Sound/Sec.c | code | +1 | ChangeLanguageSound, SND_SecRemoveSpirit, SND_SecRemoveMap, SND_SecRemovePlayer, SND_SecLoadSpirit |
| src/Sound/SndVoice.c | 1129-1186+ | +12 | text of 2 functions from SND_LoadRandSeFromFileInMemory on, code of the last 2 to SND_LoadRandSeFromFileInMemory |
| src/Sound/VagStm.c | code | +1 | PlayGeneralVagStm, PlayVoiceVagStm |
| src/Sound/VagStm.c | code | +1 | PlayVoiceVagStm, PlayBgmVagStm |
| src/Sound/VagStm.c | code | +1 | PlayBgmVagStm, GetVagMasterVolume, SetVagMasterVolume, CheckVagStmFade, UpdateVagStmFade |
| src/Sound/VagStm.c | code | +3 | 6 functions, SetVagStmFade to SetUpVagStm |
| src/Tex.c | 636-661+ | +12 | text of 1 functions from SetMdlShiftTexPacket on, code of the last 1 to SetMdlShiftTexPacket |
| src/Tex.c | code | +30 | 14 functions, SetMdlShiftTexPacket to SetTm2Data |
| src/TexEffect.c | code | +2 | MakeCrackWall, CheckCrackWall, SetCrackWall, MakeBloodStain |
| src/Title.c | 3077-3279 | +1 | TitleDraw |
| src/Title.c | 3580-3703 | +3 | TitleDraw, DrawSelectCursor, DrawTexture, DrawMessage, LoadTitleModel |
| src/Title.c | 3704-3881 | +5 | LoadTitleModel, SetCharaPos, DrawTitleModel, SetPointLight, SetScreenPointLight |
| src/Title.c | 3881-3985+ | +169 | text of 1 functions from SetScreenPointLight on, code of the last 5 to LoadTitleModel |
| src/Title.c | code | +4 | LoadTitleModel, DrawMessage, DrawTexture, DrawSelectCursor, TitleDraw |
| src/Title.c | code | +32 | TitleDraw, UpdateChapterCursor, CheckMCResult, TitleControl |
| src/menu/KnMenuModel.c | 369-595 | +12 | KnMenuModelMng_Update, KnMenuModelMng_Draw |
| src/menu/KnMenuModel.c | 605-619 | +2 | KnMenuModelMng_Draw |
| src/menu/KnMenuModel.c | 620-767 | +3 | KnMenuModelMng_Draw |
| src/menu/KnMenuModel.c | 869-1014 | +2 | KnMenuModelMng_Draw, Menu_ReLoadFile_MapIconData, KnMenuMedelDrawMap |
| src/menu/KnMenuModel.c | 1016-1019 | +2 | KnMenuMedelDrawMap |
| src/menu/KnMenuModel.c | 1020-1042 | +2 | KnMenuMedelDrawMap |
| src/menu/KnMenuModel.c | 1042-1126 | +1 | KnMenuMedelDrawMap |
| src/menu/KnMenuModel.c | 1126-1151 | +2 | KnMenuMedelDrawMap |
| src/menu/KnMenuModel.c | 1151-1226 | +3 | KnMenuMedelDrawMap |
| src/menu/KnMenuModel.c | 1226-1704+ | +30 | text of 5 functions from KnMenuMedelDrawMap on, code of the last 2 to KnMenuModelMng_ReMakeMdl |
| src/menu/KnMenuModel.c | code | +5 | KnMenuModelMng_ReLoadMdl, KnMenuModelMng_Delete, KnMenuMedelDrawMap |
| src/menu/KnMenuModel.c | code | +4 | Menu_ReLoadFile_MapIconData, KnMenuModelMng_Draw |
| src/menu/KnMenuModel.c | code | +5 | KnMenuModelMng_Draw, KnMenuModelMng_Update |
| src/menu/KuonMenu.c | 731-1108+ | +3 | text of 12 functions from KnMenuMng_CallMenu_ on, code of the last 14 to KnMenuMng_ReMakeMenu |
| src/menu/MenuCtrl.c | code | +31 | MenuCtrlMng_Update_ExeWaitFunc, MenuCtrlMng_Update |
| src/menu/MenuCtrl.c | code | +9 | MenuCtrlMng_Update, MenuCtrlMng_GetTexId, MenuCtrlMng_Free, MenuCtrlMng_Alloc |
| src/menu/MenuCtrl.c | code | +7 | MenuCtrlMng_Alloc, MenuCtrlMng_Init |
| src/menu/MenuItem.c | 1235-1480+ | +68 | text of 2 functions from MenuItemMng_MakeAndKickSpritePacket on, code of the last 4 to MenuItemMng_Draw |
| src/menu/MenuItem.c | code | +74 | MenuItemMng_Draw, MenuItemMng_RelativeData_Add, MenuItemMng_Update |
| src/menu/MenuItem.c | code | +6 | MenuItemMng_Update, MenuItemMng_Init |
| src/menu/MenuTD.c | 456-466+ | +25 | text of 1 functions from Menu_TD_DrawDialog on, code of the last 1 to Menu_TD_DrawDialog |
| src/menu/MenuTD.c | code | +13 | Menu_TD_DrawDialog, Menu_TD_Draw, Menu_TD_Update |
| src/menu/menu_util.c | 0-7101 | +3 | a variable's initialiser on one side |
| src/menu/menu_util.c | 7101-7123 | +1 | Menu_DialogDraw |
| src/menu/menu_util.c | 7125-7249+ | +11 | text of 8 functions from Menu_DialogDraw on, code of the last 8 to Menu_DialogDraw |
| src/menu/menu_util.c | code | +7 | Menu_DialogDraw, Menu_DialogUpdate, MenuReLoadFile |
| src/menu/menu_util.c | code | +45 | MenuReLoadFile, Menu_GetLastReloadType, Menu_FileReadCallBack, MenuReadFile, Memu_CtrlFunc |
| src/menu/menu_util.c | code | +4 | Memu_CtrlFunc, SetCtrlFuncCtrlId, SetCtrlFuncMenuId, Menu_CallMenu, GetKeyState |
| src/menu/menu_util.c | code | +19 | 15 functions, GetKeyState to MI_Evrfrm_MapTex |
| src/menu/menu_util.c | code | +36 | between MI_Check_MapTex and MI_Evrfrm_MapTex |
| src/menu/menu_util.c | code | +30 | MI_Check_MapTex, MI_Init_MapTex, MI_Evrfrm_MapTex |
| src/menu/menu_util.c | code | +4 | 9 functions, MI_Evrfrm_MapTex to Menu_ReLoadSetTex |
| src/menu/menu_util.c | code | +2 | 22 functions, Menu_ReLoadSetTex to MI_Evrfrm_BtnGuide |
| src/menu/menu_util.c | code | +7 | 11 functions, MI_Evrfrm_BtnGuide to MI_Evrfrm_HelpStr |
| src/menu/menu_util.c | code | +411 | 42 functions, MI_Evrfrm_HelpStr to MI_Evrfrm_Load |
| src/menu/menu_util.c | code | +170 | 18 functions, MI_Evrfrm_Load to MI_Get_Memoca |
| src/menu/menu_util.c | code | +42 | 13 functions, MI_Get_Memoca to MI_Evrfrm_ItemStr |
| src/menu/menu_util.c | code | +13 | MI_CntDown_ItemStr, MI_CntUp_ItemStr |
| src/menu/menu_util.c | code | +1 | 7 functions, MI_CntUp_ItemStr to MI_Evrfrm_Num |
| src/menu/menu_util.c | code | +14 | 21 functions, MI_Evrfrm_Num to MI_Evrfrm_ItemScrl |
| src/menu/menu_util.c | code | +1 | MI_CntUp_ItemScrl, Menu_CursorMoveNext |
| src/menu/menu_util.c | code | +25 | Menu_ScrlCheck_down, MI_Decide_ItemScrl |
| src/menu/menu_util.c | code | +14 | 16 functions, MI_Decide_ItemScrl to MI_Evrfrm_CngTex |
| src/menu/menu_util.c | code | +23 | 13 functions, MI_Evrfrm_CngTex to GetItemData |
| src/menu/menu_util.c | code | +3 | 74 functions, GetItemData to MI_Check_Top |
| src/msg_util.c | 191-226+ | +1 | text of 1 functions from Msg_DrawPageIcon on, code of the last 1 to Msg_DrawPageIcon |
| src/sfx/PtclMng.c | 353-2961 | +93 | 27 functions, PtclMng_InitDebug to __SFX_DrawPtclSprite2 |
| src/sfx/PtclMng.c | 2961-5222 | +47 | 26 functions, __SFX_DrawPtclSprite2 to __SFX_DrawPtclFireFly |
| src/sfx/PtclMng.c | 5222-5309 | +3 | __SFX_DrawPtclFireFly, _SubFunc_Plume_Move |
| src/sfx/PtclMng.c | 5309-6415+ | +111 | text of 10 functions from _SubFunc_Plume_Move on, code of the last 3 to __SFX_ActModel2 |
| src/sfx/PtclMng.c | code | +3 | __SFX_ActModel2, __SFX_InitModel2 |
| src/sfx/PtclMng.c | code | +47 | 24 functions, __SFX_InitModel2 to __SFX_InitConnectedSprite |
| src/sfx/PtclMng.c | code | +1 | __SFX_InitConnectedSprite, __SFX_EndPtclTracer, __SFX_ActTracer, __SFX_InitTracer |
| src/sfx/PtclMng.c | code | +27 | 32 functions, __SFX_InitTracer to PtclMng_SfxCreate |
| src/sfx/Sfx.c | 383-1007+ | +168 | text of 21 functions from SFX_Action on, code of the last 23 to SFX_Initialize |
| src/sfx/SfxDomanString.c | 306-394 | +6 | SfxDomanString_Draw, _SetPlateVert |
| src/sfx/SfxDomanString.c | 397-410+ | +2 | text of 1 functions from _SetPlateVert on, code of the last 2 to SfxDomanString_Draw |
| src/sfx/SfxDraw.c | 302-338 | +1 | SfxDraw_DrawSprite_Wld, SfxDraw_DrawSprite_Wld2 |
| src/sfx/SfxDraw.c | 338-538 | +1 | SfxDraw_DrawSprite_Wld2, SfxDraw_DrawSprite_Wld2Pt |
| src/sfx/SfxDraw.c | 538-1535 | +63 | 9 functions, SfxDraw_DrawSprite_Wld2Pt to SfxDraw_SetTexture_FrameBuff |
| src/sfx/SfxDraw.c | 1535-2199+ | +405 | text of 4 functions from SfxDraw_SetTexture_FrameBuff on, code of the last 7 to _MakePacket_DrawSprite2 |
| src/sfx/SfxFileIO.c | code | +14 | _LoadFile_Setting, SfxFIO_CallBack_FinishLoadSfxBindFile, SfxFIO_CheckLoadSfxBindFile |
| src/sfx/SfxFog.c | 235-261+ | +2 | text of 2 functions from SfxFog_StartDrama on, code of the last 2 to SfxFog_StartDrama |
| src/sfx/SfxMng.c | 294-2469 | +273 | 23 functions, SfxMng_InitSystem to __SFXMNG_CallEmitter_Act |
| src/sfx/SfxMng.c | 2469-3254 | +6 | 10 functions, __SFXMNG_CallEmitter_Act to __SFXMNG_Spirit_Act |
| src/sfx/SfxMng.c | 3255-3658 | +7 | 9 functions, __SFXMNG_Spirit_Act to __SFXMNG_Karyu_Init |
| src/sfx/SfxMng.c | 3658-3665 | +2 | __SFXMNG_Karyu_Init |
| src/sfx/SfxMng.c | 3665-3865 | +2 | __SFXMNG_Karyu_Init, __SFXMNG_Karyu_Act, __SFXMNG_Karyu_End, __SFXMNG_WolfCard_Init |
| src/sfx/SfxMng.c | 3865-4441 | +15 | 14 functions, __SFXMNG_WolfCard_Init to _SubFunc_Plume_Move |
| src/sfx/SfxMng.c | 4441-5142+ | +56 | text of 10 functions from _SubFunc_Plume_Move on, code of the last 6 to __SFXMNG_DmyPolyHoming_Init |
| src/sfx/SfxMng.c | code | +14 | __SFXMNG_DmyPolyHoming_Init, __SFXMNG_Plume_End, __SFXMNG_Plume_Act, __SFXMNG_Plume_Init |
| src/sfx/SfxMng.c | code | +61 | 28 functions, __SFXMNG_Plume_Init to __SFXMNG_HitObject_EneHit_CallBack |
| src/sfx/SfxMng.c | code | +63 | 6 functions, __SFXMNG_HitObject_EneHit_CallBack to __SFXMNG_CallSfx_Init |
| src/sfx/SfxMng.c | code | +796 | 24 functions, __SFXMNG_CallSfx_Init to SfxMng_SfxCreate |
| src/sfx/SfxMng.c | code | +2 | SfxMng_SfxCreate, SfxMng_InitSystem |
| src/sfx/SfxTracer.c | 352-633 | +4 | _DrawCross, _DrawBelt |
| src/util.c | 57-187+ | +20 | text of 8 functions from _MemAlloc on, code of the last 8 to _MemAlloc |
