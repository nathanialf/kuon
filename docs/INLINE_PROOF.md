# `inline` in game code: what it is needed for

Written and checked by `tools/proof/inline_proof.py`. The text is by hand, the
tables are the tool's output. Rerun it, and fail when a table differs, with

```sh
.venv/bin/python -I tools/proof/inline_proof.py --check
```

The sources are the tree's: every C file that `config/flags.aug2.txt` compiles
with the game's row (`landed()` in the driver). A source the driver names that is
not in the tree gives an UNTESTED row, and so does an item of an inventory that
has no test; any such row fails the run. The compiler is pinned by SHA-1.

`docs/DECISIONS.md`, "Rulings by the heuristic", 1 (a ruling the maintainer left
to the supervisor), grants the exception for the first 29 definitions named here;
`GetAlpha` (case E), `RhrCheckHitParam` (case F), `SetMdlObjWMat` (case G) and `GetWindVec`
(case H) are later rulings of the supervisor on the same bar. They have landed (`SfxFormat.c`, `Rta.c`, `SfxCommon.h`, `SfxDraw.c`), each with a row
in `tools/dev_native_allow.txt`. Ticket F21 of `docs/FINISHING.md` reruns this
driver on the finished tree; an exception that then fails is taken out.

## Answer

The question has two halves, and the compiler answers them separately.

**The literal bar, "nothing else at all", is not met by any case.** What is left
beside the keyword is one of two `#pragma` constructions, which
`tools/check_dev_native.py` refuses. No form without the keyword and without a
pragma was found for the seven cases below, but for one that the types refute
(case F), and for a local without its type, cast back at each use, which the rules
refuse as a crutch (cases G and H). (Case D, `DrawOT.c`'s own product, needs none.)

| Case | Keyword | What else gives the same bytes and symbols |
| --- | --- | --- |
| A. `SfxFormat.c`, 27 functions with binding 13 | `inline`, on each | each function a `friend` with its body in a C++ class, `#pragma cplusplus on` and `off` round it |
| B. `Rta.c`, `RtaMemAlloc` (`@STRING@RtaMemAlloc__FUi`) | `inline` | the same |
| C. the matrix product of the effect files, one definition in `SfxCommon.h` | `inline` or `static inline` | `#pragma push`, `inline_max_auto_size(32)`, `pop` round a `static` definition; or the friend |
| E. `SfxDraw.c`, `GetAlpha` | `static inline` | `#pragma sym off` and `reset` round a `static` definition |
| F. `Rta.c`, `RhrCheckHitParam` | `inline` or `static inline` | the friend; in the bytes alone also a pragma pair and a declaration in a block |
| G. `Rta.c`, `SetMdlObjWMat` | `static inline` or `inline` | the friend; `#pragma sym off` round it; a crutch: the local without its type, cast back at each use |
| H. `Rta.c`, `GetWindVec` | `static inline` or `inline` | the same |

A pragma in a project's header is ordinary for a CodeWarrior project of 2004. A
C++ class wrapped round each of 28 functions of a C file is not; it is listed
because the bar asks for everything. The symbols do not tell any of these from
the keyword: the compiler sets one bit for all of them, and unit language and
producer are the same. The debug information tells the pragma of case C from the
keyword, on one condition ("The types in `.debug`"); the friend it does not.

**Not needed, taken off the list by this study** (no keyword and no pragma):

| Function | Form that gives equal bytes |
| --- | --- |
| `MakeRotMatrix` (`Rta.c`) | a macro |
| `MulMatrix` (`DrawOT.c`) | a static function that calls four small static ones: load, two halves of the product, store |
| `MakeWSMatrix`, `WldToScr` (`SfxDraw.c`) | plain `static`, they are under the limit |
| `PlayNoAnim`'s matrix code (`Anim.c`) | landed without it |

The smallest list is therefore 33 definitions: the 27 of `SfxFormat.c`,
`RtaMemAlloc`, `RhrCheckHitParam`, `SetMdlObjWMat`, `GetWindVec`, one in `SfxCommon.h` and
`GetAlpha`. Taking the keyword from
any one of them breaks the symbol, order, bytes or type list named under
Minimality. In `SfxFormat.c` and for `RtaMemAlloc` it has to be `inline` without
`static`; for `GetAlpha` it has to be `static inline`, since `inline` alone names
its two strings `@STRING@GetAlpha__FUi...`, which the image's symbol table lacks.

## The types in `.debug`, a second witness

A plain function lists the record and array types of the parameters and locals it
uses in its file's debug information, even when every call is expanded and even
when nothing calls it. One with the keyword lists none, unless it is emitted. So
a form that adds a type the image's list lacks is not the developer's. The driver
compiles each form with `-g`, with every other static function of the same text
under the keyword so that only the one in question can add a type, and compares
with the image's list (column "Types in `.debug`" under "The game's sources" and
"Minimality").

- **C, the product: it agrees with the keyword.** Written plain, or plain between
  the pragma's `push` and `pop`, it adds the row type of its matrix parameters.
  In three of the 23 files that include `SfxCommon.h` the image has no such type:
  `SfxFileIO.c`, `SfxPLight.c` and `SfxScriptIF.c`. In the other 20 the type is
  there for other declarations. The condition: those three files include the
  header that holds the product. None of them uses it. `SfxPLight.c` needs the
  prototype of `SfxCalc_RandU32` for its bytes, the other two are equal without
  the header; if the product stood in another header than the prototypes, this
  says nothing.
- **A and B: silent.** The 27 functions of `SfxFormat.c` are emitted, so their
  types are listed under either spelling, and `RtaMemAlloc` has scalars only.
  Their evidence stays the symbol binding.
- **E, `GetAlpha`: the evidence is this witness alone.** See "Case E".
- **F, `RhrCheckHitParam`: it agrees with the keyword**, beside the bytes.
- **G and H, `SetMdlObjWMat` and `GetWindVec`: the evidence is this witness**, with
  the bytes, which need the local that brings the types. See "Cases G and H".
- No definition of the 33 is contradicted.

## Why, from the compiler's code

Addresses are of `mwccps2.exe` 3.0b38; read in its disassembly.

- **Binding.** Two places choose a symbol's binding (0x49ddd0 code, 0x49e290
  data): static gives LOCAL, else bit 0x20000 of the object's word at +0x10
  gives 13, else bit 0x40000 (`__declspec(weak)`) gives WEAK, else GLOBAL. The
  binary table lists every instruction with that constant. For a function in C
  text the only one is 0x4314e5, taken when bit 0x10 is set; that bit is the
  keyword, or C++'s rule that a function defined in a class is inline. The
  others are C++ data, and strings (0x461475, which also makes the `@STRING@`
  name) and static locals of an inline function.
- **Expansion.** A function can be expanded when it has bit 0x10 or the mark
  0x800. The mark has one writer (0x46a54d), reached when automatic inlining is
  on and the statements are at most the word 0x5b51ba. That word has two
  writers: the start value 15 and `#pragma inline_max_auto_size`. So over the
  limit there is the keyword, that pragma, or a text with fewer statements.
- **Why the product has no such text.** One asm instruction counts as a
  statement and one operand as another; the product is 32. A macro has no limit,
  but the registers of `SfxDraw.c` change, and so do the numbers in the
  compiler's local names: they count each asm operand written at a call site,
  and the image's `SfxFlicker.c` has the count of a function call (`@<n>` rows
  below). A split into functions of 14 or fewer changes when the address of the
  result is computed: the image has it before the first load, the split has it
  before the first store. An operand that a statement's instructions do not
  name is dropped, so the first statement would have to reach instruction 25.
  In `DrawOT.c` the result's address is needed late in any case, and the split
  is equal.

## What a proof of this kind leaves open

Pragmas are tried one at a time, not in pairs; that no pair matters follows from
the single writers above, not from the tables. `inline_max_size` is such a
second limit: it applies at the call, so a raised automatic limit alone does not
expand a body of more than 256 nodes (`MakeRotMatrix`). The macro and split
forms are the enumerated ones; the reason given above is what covers the rest.
The assembler is not in question: the producer string of every unit is the C
compiler's, and there is no trace of a step between compiler and linker.

## Witnesses in the image

Every symbol of the image with a binding that is not LOCAL, GLOBAL or WEAK, every place where the 28 instructions of the matrix product stand in a row, and the language and producer of every unit.

<!-- image -->
10 rows, 0 untested: 9 witness, 1 all units

| Item | Test | Result | Verdict |
| --- | --- | --- | --- |
| LOPROC FUNC in SfxFormat.c | symbol table | 27 symbols | witness |
| LOPROC OBJECT @STRING@RtaMemAlloc__FUi | symbol table | 1 symbols | witness |
| the 28 instructions of the product in DrawOT.c | .text | 4 times in 2 functions | witness |
| the 28 instructions of the product in PtclMng.c | .text | 27 times in 14 functions | witness |
| the 28 instructions of the product in SfxCommon.c | .text | 1 times in 1 functions | witness |
| the 28 instructions of the product in SfxDomanString.c | .text | 3 times in 1 functions | witness |
| the 28 instructions of the product in SfxDraw.c | .text | 9 times in 3 functions | witness |
| the 28 instructions of the product in SfxFlicker.c | .text | 4 times in 2 functions | witness |
| the 28 instructions of the product in SfxMng.c | .text | 7 times in 7 functions | witness |
| language 2, producer 'MW MIPS C Compiler' | .debug | 2862 units | all units |
<!-- /image -->

## The compiler, read

Every instruction of `mwccps2.exe` 3.0b38 that writes a constant with bit 0x20000, what each one is, the writers of the inliner's limit and mark, and a run of all landed sources through a copy of the compiler with a breakpoint on each writer. That run leaves out the files that now hold or include one of the 29 definitions.

<!-- binary -->
51 rows, 0 untested: 47 read, 2 one, 1 never reached, 1 start value and one pragma

| Item | Test | Result | Verdict |
| --- | --- | --- | --- |
| 0x425ae9 | scan for writers of bit 0x20000 | a constant of the command-line driver | read |
| 0x4314e5 | scan for writers of bit 0x20000 | the test `static or inline`, taken when the keyword's bit 0x10 is set | read |
| 0x431525 | scan for writers of bit 0x20000 | its twin | read |
| 0x4348c1 | scan for writers of bit 0x20000 | a derived object of class 0x103 (C++) | read |
| 0x44787a | scan for writers of bit 0x20000 | static member of a class template (C++) | read |
| 0x45679c | scan for writers of bit 0x20000 | virtual table (C++) | read |
| 0x461475 | scan for writers of bit 0x20000 | a string inside an inline function: names it @STRING@ | read |
| 0x461b7d | scan for writers of bit 0x20000 | a derived object of class 0x103 (C++) | read |
| 0x463f89 | scan for writers of bit 0x20000 | virtual table (C++) | read |
| 0x477d4c | scan for writers of bit 0x20000 | a static local of an inline function | read |
| 0x49f587 | scan for writers of bit 0x20000 | template instance (C++) | read |
| 0x49f9d1 | scan for writers of bit 0x20000 | template instance (C++) | read |
| 0x49fc56 | scan for writers of bit 0x20000 | template instance (C++) | read |
| 0x4a4043 | scan for writers of bit 0x20000 | back end, another word | read |
| 0x4a5783 | scan for writers of bit 0x20000 | a constant in the table of instructions (mips.c) | read |
| 0x4a57d4 | scan for writers of bit 0x20000 | a constant in the table of instructions (mips.c) | read |
| 0x4a582e | scan for writers of bit 0x20000 | a constant in the table of instructions (mips.c) | read |
| 0x4a585f | scan for writers of bit 0x20000 | a constant in the table of instructions (mips.c) | read |
| 0x4a5887 | scan for writers of bit 0x20000 | a constant in the table of instructions (mips.c) | read |
| 0x4a9028 | scan for writers of bit 0x20000 | a constant in the table of instructions (mips.c) | read |
| 0x4a9052 | scan for writers of bit 0x20000 | a constant in the table of instructions (mips.c) | read |
| 0x4a907c | scan for writers of bit 0x20000 | a constant in the table of instructions (mips.c) | read |
| 0x4a90a6 | scan for writers of bit 0x20000 | a constant in the table of instructions (mips.c) | read |
| 0x4c2d77 | scan for writers of bit 0x20000 | a returned constant (MIPSSimulation.c) | read |
| 0x4c2d97 | scan for writers of bit 0x20000 | a returned constant (MIPSSimulation.c) | read |
| 0x4c2dd2 | scan for writers of bit 0x20000 | a returned constant (MIPSSimulation.c) | read |
| 0x4c2e01 | scan for writers of bit 0x20000 | a returned constant (MIPSSimulation.c) | read |
| 0x4c9e27 | scan for writers of bit 0x20000 | a register mask (RegisterInfo.c) | read |
| 0x4c9e66 | scan for writers of bit 0x20000 | a register mask (RegisterInfo.c) | read |
| 0x4e2fe8 | scan for writers of bit 0x20000 | class template (C++) | read |
| 0x4f4641 | scan for writers of bit 0x20000 | run-time type data (C++) | read |
| 0x506c5d | scan for writers of bit 0x20000 | optimiser, another word | read |
| the automatic limit (word 0x5b51ba) | all writers | 0x41fbb5 0x44102b | start value and one pragma |
| the mark `take automatically` (0x800) | all writers | 0x46a54d | one |
| the maker of @STRING@ names (0x4536e0) | all callers | 0x461495 | one |
| a trap at every writer above | every landed game source without the keyword, headers included | all compile, 0 reach a trap | never reached |
| a trap at every writer above | the small source, plain / with `inline` on h | compiles / reaches a trap | read |
| a trap at 0x4314e5 alone | the small source with `inline` on h | reaches the trap | read |
| a trap at 0x431525 alone | the small source with `inline` on h | compiles | read |
| a trap at 0x4348c1 alone | the small source with `inline` on h | compiles | read |
| a trap at 0x44787a alone | the small source with `inline` on h | compiles | read |
| a trap at 0x45679c alone | the small source with `inline` on h | compiles | read |
| a trap at 0x461475 alone | the small source with `inline` on h | reaches the trap | read |
| a trap at 0x461b7d alone | the small source with `inline` on h | compiles | read |
| a trap at 0x463f89 alone | the small source with `inline` on h | compiles | read |
| a trap at 0x477d4c alone | the small source with `inline` on h | compiles | read |
| a trap at 0x49f587 alone | the small source with `inline` on h | compiles | read |
| a trap at 0x49f9d1 alone | the small source with `inline` on h | compiles | read |
| a trap at 0x49fc56 alone | the small source with `inline` on h | compiles | read |
| a trap at 0x4e2fe8 alone | the small source with `inline` on h | compiles | read |
| a trap at 0x4f4641 alone | the small source with `inline` on h | compiles | read |
<!-- /binary -->

## Pragmas

The names are the compiler's own on/off table and the strings its other pragma handlers load. On/off names are tried `on`, `off` and `reset`; each line is tried on the command line, at the top, in a header, round the callee, round the caller, inside the callee, as the last line and round prototypes.

<!-- pragmas -->
232 rows, 0 untested: 224 no effect, 7 no object, 1 EXPANDS

| Item | Test | Result | Verdict |
| --- | --- | --- | --- |
| little_endian | 24 compiles | - | no effect |
| longlong | 24 compiles | - | no effect |
| fp_library | 24 compiles | - | no effect |
| debug_listing | 24 compiles | - | no effect |
| interrupt | 24 compiles | - | no effect |
| inline_intrinsics | 24 compiles | - | no effect |
| far_call | 24 compiles | - | no effect |
| peephole | 24 compiles | - | no effect |
| schedule | 24 compiles | - | no effect |
| tailcall | 24 compiles | - | no effect |
| conditional_move | 24 compiles | - | no effect |
| gencvtcheck | 24 compiles | - | no effect |
| trunc | 24 compiles | - | no effect |
| prefetch | 24 compiles | - | no effect |
| sqrt | 24 compiles | - | no effect |
| floatsp32 | 24 compiles | - | no effect |
| nofpregforblkmv | 24 compiles | - | no effect |
| divbyzerocheck | 24 compiles | - | no effect |
| nomacro | 24 compiles | - | no effect |
| warn_inlineasm | 24 compiles | - | no effect |
| cats | 24 compiles | - | no effect |
| usefloatacc | 24 compiles | - | no effect |
| padloop | 24 compiles | - | no effect |
| dividefix | 24 compiles | - | no effect |
| fast_fptosi | 24 compiles | - | no effect |
| irocseglobaladdresses | 24 compiles | - | no effect |
| fastmath | 24 compiles | - | no effect |
| enable_vu0_registers | 24 compiles | - | no effect |
| vu0_register_number | 24 compiles, 16 without an object | - | no effect |
| asmsemicolcomment | 24 compiles | - | no effect |
| asmpoundcomment | 24 compiles | - | no effect |
| cplusplus | 24 compiles | - | no effect |
| ecplusplus | 24 compiles | - | no effect |
| ARM_scoping | 24 compiles | - | no effect |
| require_prototypes | 24 compiles | - | no effect |
| trigraphs | 24 compiles | - | no effect |
| only_std_keywords | 24 compiles | - | no effect |
| enumsalwaysint | 24 compiles | - | no effect |
| ANSI_strict | 24 compiles | - | no effect |
| mpwc_relax | 24 compiles | - | no effect |
| mpwc_newline | 24 compiles | - | no effect |
| ignore_oldstyle | 24 compiles | - | no effect |
| cpp_extensions | 24 compiles | - | no effect |
| pointercast_lvalue | 24 compiles | - | no effect |
| RTTI | 24 compiles | - | no effect |
| delete_exception | 24 compiles | - | no effect |
| oldalignment | 24 compiles | - | no effect |
| multibyteaware | 24 compiles | - | no effect |
| unsigned_char | 24 compiles | - | no effect |
| auto_inline | 24 compiles | - | no effect |
| inline_bottom_up | 24 compiles | - | no effect |
| inline_bottom_up_once | 24 compiles | - | no effect |
| defer_codegen | 24 compiles | - | no effect |
| direct_to_som | 24 compiles | - | no effect |
| SOMCheckEnvironment | 24 compiles | - | no effect |
| SOMCallOptimization | 24 compiles | - | no effect |
| bool | 24 compiles | - | no effect |
| _Bool | 24 compiles | - | no effect |
| longlong_enums | 24 compiles | - | no effect |
| no_tfuncinline | 24 compiles | - | no effect |
| flat_include | 24 compiles | - | no effect |
| syspath_once | 24 compiles | - | no effect |
| always_import | 24 compiles | - | no effect |
| simple_class_byval | 24 compiles | - | no effect |
| wchar_type | 24 compiles | - | no effect |
| vbase_ctor_offset | 24 compiles | - | no effect |
| vbase_abi_v2 | 24 compiles | - | no effect |
| def_inherited | 24 compiles | - | no effect |
| template_patch | 24 compiles | - | no effect |
| template_friends | 24 compiles | - | no effect |
| faster_pch_gen | 24 compiles | - | no effect |
| array_new_delete | 24 compiles | - | no effect |
| dollar_identifiers | 24 compiles | - | no effect |
| def_inline_tfuncs | 24 compiles | - | no effect |
| arg_dep_lookup | 24 compiles | - | no effect |
| simple_prepdump | 24 compiles | - | no effect |
| line_prepdump | 24 compiles | - | no effect |
| fullpath_prepdump | 24 compiles | - | no effect |
| old_mtemplparser | 24 compiles | - | no effect |
| suppress_init_code | 24 compiles | - | no effect |
| reverse_bitfields | 24 compiles | - | no effect |
| c9x | 24 compiles | - | no effect |
| c99 | 24 compiles | - | no effect |
| float_constants | 24 compiles | - | no effect |
| no_static_dtors | 24 compiles | - | no effect |
| longlong_prepeval | 24 compiles | - | no effect |
| const_strings | 24 compiles | - | no effect |
| dumpir | 24 compiles | - | no effect |
| experimental | 24 compiles | - | no effect |
| late_fixes | 24 compiles | - | no effect |
| gcc_extensions | 24 compiles | - | no effect |
| stdc_fp_contract | 24 compiles | - | no effect |
| stdc_fenv_access | 24 compiles | - | no effect |
| stdc_cx_limitedr | 24 compiles | - | no effect |
| old_argmatch | 24 compiles | - | no effect |
| optEH | 24 compiles | - | no effect |
| optEH2 | 24 compiles | - | no effect |
| new_mangler | 24 compiles | - | no effect |
| parse_func_templ | 24 compiles | - | no effect |
| parse_mfunc_templ | 24 compiles | - | no effect |
| old_depfunc_lookup | 24 compiles | - | no effect |
| show_error_filestack | 24 compiles | - | no effect |
| defer_defarg_parsing | 24 compiles | - | no effect |
| reg_class_allocs | 24 compiles | - | no effect |
| old_pragma_once | 24 compiles | - | no effect |
| new_calldeduction | 24 compiles | - | no effect |
| fullpath_file | 24 compiles | - | no effect |
| opt_classresults | 24 compiles | - | no effect |
| ushort_wchar_t | 24 compiles | - | no effect |
| microsoft_exceptions | 24 compiles | - | no effect |
| microsoft_RTTI | 24 compiles | - | no effect |
| warning_errors | 24 compiles | - | no effect |
| access_errors | 24 compiles | - | no effect |
| extended_errorcheck | 24 compiles | - | no effect |
| check_header_flags | 24 compiles | - | no effect |
| suppress_warnings | 24 compiles | - | no effect |
| warn_illpragma | 24 compiles | - | no effect |
| warn_emptydecl | 24 compiles | - | no effect |
| warn_possunwant | 24 compiles | - | no effect |
| warn_unusedvar | 24 compiles | - | no effect |
| warn_unusedarg | 24 compiles | - | no effect |
| warn_extracomma | 24 compiles | - | no effect |
| warn_hidevirtual | 24 compiles | - | no effect |
| warn_largeargs | 24 compiles | - | no effect |
| warn_implicitconv | 24 compiles | - | no effect |
| warn_impl_i2f_conv | 24 compiles | - | no effect |
| warn_impl_f2i_conv | 24 compiles | - | no effect |
| warn_impl_s2u_conv | 24 compiles | - | no effect |
| warn_notinlined | 24 compiles | - | no effect |
| warn_structclass | 24 compiles | - | no effect |
| warn_padding | 24 compiles | - | no effect |
| warn_no_side_effect | 24 compiles | - | no effect |
| warn_resultnotused | 24 compiles | - | no effect |
| warn_ptr_int_conv | 24 compiles | - | no effect |
| warn_no_typename | 24 compiles | - | no effect |
| warn_filenamecaps | 24 compiles | - | no effect |
| warn_filenamecaps_system | 24 compiles | - | no effect |
| warn_no_explicit_virtual | 24 compiles | - | no effect |
| warn_pch_portability | 24 compiles | - | no effect |
| warn_uninitializedvar | 24 compiles | - | no effect |
| warn_illunionmembers | 24 compiles | - | no effect |
| align_array_members | 24 compiles | - | no effect |
| dont_reuse_strings | 24 compiles | - | no effect |
| pool_strings | 24 compiles | - | no effect |
| explicit_zero_data | 24 compiles | - | no effect |
| readonly_strings | 24 compiles | - | no effect |
| thread_safe_init | 24 compiles | - | no effect |
| opt_common_subs | 24 compiles | - | no effect |
| opt_loop_invariants | 24 compiles | - | no effect |
| opt_propagation | 24 compiles | - | no effect |
| opt_unroll_loops | 24 compiles | - | no effect |
| opt_lifetimes | 24 compiles | - | no effect |
| opt_strength_reduction | 24 compiles | - | no effect |
| opt_strength_reduction_strict | 24 compiles | - | no effect |
| opt_dead_code | 24 compiles | - | no effect |
| opt_dead_assignments | 24 compiles | - | no effect |
| opt_vectorize_loops | 24 compiles | - | no effect |
| opt_pointer_analysis | 24 compiles | - | no effect |
| opt_scalarize | 24 compiles | - | no effect |
| opt_prelinearize | 24 compiles | - | no effect |
| opt_treetransformation | 24 compiles | - | no effect |
| opt_arithtransformation | 24 compiles | - | no effect |
| opt_rebuildconditionals | 72 compiles | - | no effect |
| opt_rebuildconditionals | 72 compiles | - | no effect |
| opt_rebuildconditionals | 72 compiles | - | no effect |
| opt_rebuildlogicals | 24 compiles | - | no effect |
| opt_generateconditionalassignments | 24 compiles | - | no effect |
| opt_removeemptyloops | 24 compiles | - | no effect |
| opt_alwaysdumpopts | 24 compiles | - | no effect |
| opt_rotateloops | 24 compiles | - | no effect |
| opt_optimizenonregaccess | 24 compiles | - | no effect |
| opt_movepostops | 24 compiles | - | no effect |
| opt_findoptimalunrollfactor | 24 compiles | - | no effect |
| opt_findoptimalvectorunrollfactor | 24 compiles | - | no effect |
| opt_unrollpostloop | 24 compiles | - | no effect |
| opt_unrollvectorpostloop | 24 compiles | - | no effect |
| opt_createvectortemps | 24 compiles | - | no effect |
| opt_unpromotetypes | 24 compiles | - | no effect |
| opt_dumptypes | 24 compiles | - | no effect |
| opt_scalarizebitfields | 24 compiles | - | no effect |
| opt_propagatemultiplydivideassignments | 24 compiles | - | no effect |
| opt_moveinvariantsinaddressexpr | 24 compiles | - | no effect |
| opt_convertfpconsts | 24 compiles | - | no effect |
| opt_markcounterloops | 24 compiles | - | no effect |
| opt_markvariablecounterloops | 24 compiles | - | no effect |
| opt_pulloutconstants | 24 compiles | - | no effect |
| opt_defineargorder | 24 compiles | - | no effect |
| on | a value, not a pragma | tried with the names it belongs to | no effect |
| off | a value, not a pragma | tried with the names it belongs to | no effect |
| reset | a value, not a pragma | tried with the names it belongs to | no effect |
| list | a value, not a pragma | tried with the names it belongs to | no effect |
| smart | 8 compiles | - | no effect |
| align | 40 compiles, 5 without an object | - | no effect |
| optimization_level | 40 compiles | - | no effect |
| once | 16 compiles | - | no effect |
| notonce | 8 compiles | - | no effect |
| unused | 24 compiles, 15 without an object | - | no effect |
| template_depth | 8 compiles | - | no effect |
| inline_depth | 80 compiles | - | no effect |
| inline_max_size | 64 compiles | - | no effect |
| inline_max_total_size | 72 compiles | - | no effect |
| inline_max_auto_size | 64 compiles | M: inline_max_auto_size(32), command line, inline_max_auto_size(32), top of the file, inline_max_auto_size(32), a header, inline_max_auto_size(32), round the callee, inline_max_auto_size(32), in the callee, inline_max_auto_size(255), command line, inline_max_auto_size(255), top of the file, inline_max_auto_size(255), a header and 12 more; S: inline_max_auto_size(32), command line, inline_max_auto_size(32), top of the file, inline_max_auto_size(32), a header, inline_max_auto_size(32), round the callee, inline_max_auto_size(32), in the callee, inline_max_auto_size(255), command line, inline_max_auto_size(255), top of the file, inline_max_auto_size(255), a header and 12 more | EXPANDS |
| opt_pointer_analysis_mode | 40 compiles | - | no effect |
| options | 8 compiles, 1 without an object | - | no effect |
| segment | 8 compiles | - | no effect |
| push | 8 compiles | - | no effect |
| pop | 8 compiles | - | no effect |
| parameter | 8 compiles | - | no effect |
| overload | 8 compiles, 8 without an object | - | no object |
| mark | 8 compiles | - | no effect |
| precompile_target | 8 compiles | - | no effect |
| message | 8 compiles | - | no effect |
| opt_full_unroll_limit | 48 compiles, 8 without an object | - | no effect |
| opt_unroll_count | 48 compiles, 8 without an object | - | no effect |
| opt_unroll_instr_count | 48 compiles, 8 without an object | - | no effect |
| exception_terminate | 8 compiles | - | no effect |
| exception_arrayinit | 8 compiles, 8 without an object | - | no object |
| exception_magic | 8 compiles | - | no effect |
| SOMReleaseOrder | 8 compiles, 8 without an object | - | no object |
| SOMClassVersion | 8 compiles, 8 without an object | - | no object |
| SOMMetaClass | 8 compiles, 8 without an object | - | no object |
| SOMCallStyle | 16 compiles, 16 without an object | - | no object |
| BeginErrorCheck | 8 compiles | - | no effect |
| EndErrorCheck | 8 compiles, 8 without an object | - | no object |
| defined | a value, not a pragma | tried with the names it belongs to | no effect |
| pack | 32 compiles, 1 without an object | - | no effect |
| cgswitch | 16 compiles, 1 without an object | - | no effect |
| processor | 16 compiles | - | no effect |
| maxtempforblkmv | 32 compiles | - | no effect |
| vu0_register_number | 16 compiles | - | no effect |
| section | 40 compiles, 4 without an object | - | no effect |
| define_section | 64 compiles, 8 without an object | - | no effect |
<!-- /pragmas -->

## Keywords, `__declspec`, `__attribute__`

Every word of the tokenizer's table and every argument the two parsers compare with, at nine places of a declaration, on M, S and h, in C, C99 and C++. A word refused at every place is `no object`.

<!-- keywords -->
161 rows, 0 untested: 116 no object, 42 no effect, 3 EXPANDS BINDS

| Item | Test | Result | Verdict |
| --- | --- | --- | --- |
| `auto` | 78 compiles, 78 without an object | - | no object |
| `asm` | 78 compiles, 69 without an object | - | no effect |
| `and` | 78 compiles, 78 without an object | - | no object |
| `and_eq` | 78 compiles, 78 without an object | - | no object |
| `break` | 78 compiles, 78 without an object | - | no object |
| `bool` | 78 compiles, 78 without an object | - | no object |
| `bitand` | 78 compiles, 78 without an object | - | no object |
| `bitor` | 78 compiles, 78 without an object | - | no object |
| `case` | 78 compiles, 78 without an object | - | no object |
| `char` | 78 compiles, 78 without an object | - | no object |
| `const` | 78 compiles, 48 without an object | - | no effect |
| `continue` | 78 compiles, 78 without an object | - | no object |
| `const_cast` | 78 compiles, 78 without an object | - | no object |
| `catch` | 78 compiles, 78 without an object | - | no object |
| `class` | 78 compiles, 78 without an object | - | no object |
| `compl` | 78 compiles, 78 without an object | - | no object |
| `default` | 78 compiles, 78 without an object | - | no object |
| `do` | 78 compiles, 78 without an object | - | no object |
| `double` | 78 compiles, 78 without an object | - | no object |
| `delete` | 78 compiles, 78 without an object | - | no object |
| `dynamic_cast` | 78 compiles, 78 without an object | - | no object |
| `else` | 78 compiles, 78 without an object | - | no object |
| `enum` | 78 compiles, 78 without an object | - | no object |
| `extern` | 78 compiles, 57 without an object | - | no effect |
| `explicit` | 78 compiles, 78 without an object | - | no object |
| `export` | 78 compiles, 78 without an object | - | no object |
| `float` | 78 compiles, 78 without an object | - | no object |
| `for` | 78 compiles, 78 without an object | - | no object |
| `friend` | 78 compiles, 78 without an object | - | no object |
| `false` | 78 compiles, 78 without an object | - | no object |
| `goto` | 78 compiles, 78 without an object | - | no object |
| `if` | 78 compiles, 78 without an object | - | no object |
| `int` | 78 compiles, 78 without an object | - | no object |
| `inline` | 78 compiles, 18 without an object | B13: h before (c), h before the name (c), h on the prototype (c), h instead of static (c), h on a later prototype (c), h with extern (c), h before (c99), h before the name (c99) and 10 more; M: M before (c), M after static (c), M before the name (c), M on the prototype (c), M instead of static (c), M with extern (c), M before (c99), M after static (c99) and 10 more; S: S before (c), S after static (c), S before the name (c), S on the prototype (c), S instead of static (c), S with extern (c), S before (c99), S after static (c99) and 10 more; STR: h before (c), h before the name (c), h on the prototype (c), h instead of static (c), h with extern (c), h before (c99), h before the name (c99), h on the prototype (c99) and 7 more | EXPANDS BINDS |
| `long` | 78 compiles, 78 without an object | - | no object |
| `mutable` | 78 compiles, 71 without an object | - | no effect |
| `new` | 78 compiles, 78 without an object | - | no object |
| `namespace` | 78 compiles, 78 without an object | - | no object |
| `not` | 78 compiles, 78 without an object | - | no object |
| `not_eq` | 78 compiles, 78 without an object | - | no object |
| `operator` | 78 compiles, 78 without an object | - | no object |
| `or` | 78 compiles, 78 without an object | - | no object |
| `or_eq` | 78 compiles, 78 without an object | - | no object |
| `pascal` | 78 compiles, 48 without an object | - | no effect |
| `private` | 78 compiles, 78 without an object | - | no object |
| `protected` | 78 compiles, 78 without an object | - | no object |
| `public` | 78 compiles, 78 without an object | - | no object |
| `register` | 78 compiles, 78 without an object | - | no object |
| `return` | 78 compiles, 78 without an object | - | no object |
| `reinterpret_cast` | 78 compiles, 78 without an object | - | no object |
| `restrict` | 78 compiles, 78 without an object | - | no object |
| `short` | 78 compiles, 78 without an object | - | no object |
| `signed` | 78 compiles, 78 without an object | - | no object |
| `sizeof` | 78 compiles, 78 without an object | - | no object |
| `static` | 69 compiles, 49 without an object | - | no effect |
| `struct` | 78 compiles, 78 without an object | - | no object |
| `switch` | 78 compiles, 78 without an object | - | no object |
| `static_cast` | 78 compiles, 78 without an object | - | no object |
| `typedef` | 78 compiles, 78 without an object | - | no object |
| `typeof` | 78 compiles, 78 without an object | - | no object |
| `this` | 78 compiles, 78 without an object | - | no object |
| `true` | 78 compiles, 78 without an object | - | no object |
| `template` | 78 compiles, 78 without an object | - | no object |
| `try` | 78 compiles, 78 without an object | - | no object |
| `throw` | 78 compiles, 78 without an object | - | no object |
| `typeid` | 78 compiles, 78 without an object | - | no object |
| `typename` | 78 compiles, 78 without an object | - | no object |
| `union` | 78 compiles, 78 without an object | - | no object |
| `unsigned` | 78 compiles, 78 without an object | - | no object |
| `using` | 78 compiles, 78 without an object | - | no object |
| `void` | 78 compiles, 78 without an object | - | no object |
| `volatile` | 78 compiles, 43 without an object | - | no effect |
| `virtual` | 78 compiles, 78 without an object | - | no object |
| `while` | 78 compiles, 78 without an object | - | no object |
| `wchar_t` | 78 compiles, 78 without an object | - | no object |
| `xor` | 78 compiles, 78 without an object | - | no object |
| `xor_eq` | 78 compiles, 78 without an object | - | no object |
| `__stdcall` | 78 compiles, 78 without an object | - | no object |
| `__cdecl` | 78 compiles, 78 without an object | - | no object |
| `__fastcall` | 78 compiles, 78 without an object | - | no object |
| `__3dcall` | 78 compiles, 78 without an object | - | no object |
| `__ssecall` | 78 compiles, 78 without an object | - | no object |
| `__sse2call` | 78 compiles, 78 without an object | - | no object |
| `__declspec` | 78 compiles, 78 without an object | - | no object |
| `__asm` | 78 compiles, 69 without an object | - | no effect |
| `__asm__` | 78 compiles, 69 without an object | - | no effect |
| `__const` | 78 compiles, 48 without an object | - | no effect |
| `__const__` | 78 compiles, 48 without an object | - | no effect |
| `__volatile` | 78 compiles, 43 without an object | - | no effect |
| `__volatile__` | 78 compiles, 43 without an object | - | no effect |
| `__inline` | 78 compiles, 18 without an object | B13: h before (c), h before the name (c), h on the prototype (c), h instead of static (c), h on a later prototype (c), h with extern (c), h before (c99), h before the name (c99) and 10 more; M: M before (c), M after static (c), M before the name (c), M on the prototype (c), M instead of static (c), M with extern (c), M before (c99), M after static (c99) and 10 more; S: S before (c), S after static (c), S before the name (c), S on the prototype (c), S instead of static (c), S with extern (c), S before (c99), S after static (c99) and 10 more; STR: h before (c), h before the name (c), h on the prototype (c), h instead of static (c), h with extern (c), h before (c99), h before the name (c99), h on the prototype (c99) and 7 more | EXPANDS BINDS |
| `__inline__` | 78 compiles, 18 without an object | B13: h before (c), h before the name (c), h on the prototype (c), h instead of static (c), h on a later prototype (c), h with extern (c), h before (c99), h before the name (c99) and 10 more; M: M before (c), M after static (c), M before the name (c), M on the prototype (c), M instead of static (c), M with extern (c), M before (c99), M after static (c99) and 10 more; S: S before (c), S after static (c), S before the name (c), S on the prototype (c), S instead of static (c), S with extern (c), S before (c99), S after static (c99) and 10 more; STR: h before (c), h before the name (c), h on the prototype (c), h instead of static (c), h with extern (c), h before (c99), h before the name (c99), h on the prototype (c99) and 7 more | EXPANDS BINDS |
| `__restrict` | 78 compiles, 78 without an object | - | no object |
| `__restrict__` | 78 compiles, 78 without an object | - | no object |
| `__attribute__` | 78 compiles, 78 without an object | - | no object |
| `__far` | 78 compiles, 78 without an object | - | no object |
| `__alignof__` | 78 compiles, 78 without an object | - | no object |
| `__typeof__` | 78 compiles, 78 without an object | - | no object |
| `_Bool` | 78 compiles, 78 without an object | - | no object |
| `_Complex` | 78 compiles, 78 without an object | - | no object |
| `_Imaginary` | 78 compiles, 78 without an object | - | no object |
| `__fixed__8x8` | 78 compiles, 78 without an object | - | no object |
| `__int128` | 78 compiles, 78 without an object | - | no object |
| `__declspec(internal)` | 78 compiles, 18 without an object | - | no effect |
| `__declspec(import)` | 78 compiles, 18 without an object | - | no effect |
| `__declspec(dllimport)` | 78 compiles, 18 without an object | - | no effect |
| `__declspec(export)` | 78 compiles, 18 without an object | - | no effect |
| `__declspec(dllexport)` | 78 compiles, 18 without an object | - | no effect |
| `__declspec(lib_export)` | 78 compiles, 18 without an object | - | no effect |
| `__declspec(weak)` | 78 compiles, 18 without an object | - | no effect |
| `__declspec(novtable)` | 78 compiles, 78 without an object | - | no object |
| `__declspec(section "text")` | 78 compiles, 78 without an object | - | no object |
| `__declspec(section "init")` | 78 compiles, 78 without an object | - | no object |
| `__declspec(section ".text2")` | 78 compiles, 78 without an object | - | no object |
| `__declspec(standard)` | 78 compiles, 78 without an object | - | no object |
| `__declspec(RWX)` | 78 compiles, 78 without an object | - | no object |
| `__declspec(near_absolute)` | 78 compiles, 78 without an object | - | no object |
| `__declspec(far_absolute)` | 78 compiles, 78 without an object | - | no object |
| `__declspec(near_code)` | 78 compiles, 78 without an object | - | no object |
| `__declspec(far_code)` | 78 compiles, 78 without an object | - | no object |
| `__declspec(near_data)` | 78 compiles, 78 without an object | - | no object |
| `__declspec(far_data)` | 78 compiles, 78 without an object | - | no object |
| `__declspec(R)` | 78 compiles, 78 without an object | - | no object |
| `__declspec(RW)` | 78 compiles, 78 without an object | - | no object |
| `__declspec(RX)` | 78 compiles, 78 without an object | - | no object |
| `__declspec(text16)` | 78 compiles, 78 without an object | - | no object |
| `__declspec(sdata)` | 78 compiles, 18 without an object | - | no effect |
| `__declspec(zdata)` | 78 compiles, 18 without an object | - | no effect |
| `__declspec(lit4)` | 78 compiles, 18 without an object | - | no effect |
| `__declspec(lit8)` | 78 compiles, 18 without an object | - | no effect |
| `__declspec(pinit)` | 78 compiles, 18 without an object | - | no effect |
| `__declspec(init)` | 78 compiles, 18 without an object | - | no effect |
| `__declspec(text)` | 78 compiles, 18 without an object | - | no effect |
| `__declspec(rodata)` | 78 compiles, 18 without an object | - | no effect |
| `__declspec(exception)` | 78 compiles, 18 without an object | - | no effect |
| `__declspec(exceptix)` | 78 compiles, 18 without an object | - | no effect |
| `__declspec(picrelo)` | 78 compiles, 78 without an object | - | no object |
| `__attribute__((const))` | 78 compiles, 51 without an object | - | no effect |
| `__attribute__((aligned))` | 78 compiles, 78 without an object | - | no object |
| `__attribute__((aligned(16)))` | 78 compiles, 51 without an object | - | no effect |
| `__attribute__((__aligned__))` | 78 compiles, 78 without an object | - | no object |
| `__attribute__((__aligned__(16)))` | 78 compiles, 51 without an object | - | no effect |
| `__attribute__((nothrow))` | 78 compiles, 60 without an object | - | no effect |
| `__attribute__((__nothrow__))` | 78 compiles, 60 without an object | - | no effect |
| `__attribute__((section))` | 78 compiles, 78 without an object | - | no object |
| `__attribute__((section(".t2")))` | 78 compiles, 78 without an object | - | no object |
| `__attribute__((__section__))` | 78 compiles, 78 without an object | - | no object |
| `__attribute__((__section__(".t2")))` | 78 compiles, 78 without an object | - | no object |
| `__attribute__((mode))` | 78 compiles, 78 without an object | - | no object |
| `__attribute__((mode(__TI__)))` | 78 compiles, 78 without an object | - | no object |
| `__attribute__((__mode__))` | 78 compiles, 78 without an object | - | no object |
| `__attribute__((__mode__(__TI__)))` | 78 compiles, 78 without an object | - | no object |
| `__attribute__((TI))` | 78 compiles, 51 without an object | - | no effect |
| `__attribute__((noreturn))` | 78 compiles, 51 without an object | - | no effect |
| `__attribute__((__noreturn__))` | 78 compiles, 51 without an object | - | no effect |
| `__attribute__((unused))` | 78 compiles, 51 without an object | - | no effect |
| `__attribute__((__unused__))` | 78 compiles, 51 without an object | - | no effect |
| `__attribute__((function_summary))` | 78 compiles, 78 without an object | - | no object |
| `__attribute__((function_summary(16)))` | 78 compiles, 78 without an object | - | no object |
| `__attribute__((always_inline))` | 78 compiles, 51 without an object | - | no effect |
| `__attribute__((weak))` | 78 compiles, 51 without an object | - | no effect |
<!-- /keywords -->

## Options of the compiler

Every option `-help all,obsolete,ignored,deprecated,meaningless,compatible` prints, with every value it lists.

<!-- options -->
78 rows, 0 untested: 66 no effect, 11 no object, 1 EXPANDS

| Item | Test | Result | Verdict |
| --- | --- | --- | --- |
| `-help [keyword[,...]]` | 1 compiles | - | no effect |
| `-version` | 1 compiles | - | no effect |
| `-timing` | 1 compiles | - | no effect |
| `-progress` | 1 compiles | - | no effect |
| `-v[erbose]` | 1 compiles | - | no effect |
| `-search` | 1 compiles | - | no effect |
| `-[no]wraplines` | 2 compiles | - | no effect |
| `-maxerrors max` | 1 compiles | - | no effect |
| `-maxwarnings max` | 1 compiles | - | no effect |
| `-msgstyle keyword` | 5 compiles | - | no effect |
| `-[no]stderr` | 2 compiles | - | no effect |
| `-c` | 1 compiles | - | no effect |
| `-[no]codegen` | 2 compiles, 1 without an object | - | no effect |
| `-[no]convertpaths` | 2 compiles | - | no effect |
| `-cwd keyword` | 4 compiles | - | no effect |
| `-D+ / -d[efine]` | 2 compiles | - | no effect |
| `-[no]defaults` | 2 compiles | - | no effect |
| `-dis[assemble]` | 1 compiles, 1 without an object | - | no object |
| `-E` | 1 compiles, 1 without an object | - | no object |
| `-EP` | 1 compiles, 1 without an object | - | no object |
| `-ext extension` | 1 compiles | - | no effect |
| `-gccinc[ludes]` | 1 compiles | - | no effect |
| `-i- / -I-` | 2 compiles | - | no effect |
| `-I+ / -i path` | 2 compiles | - | no effect |
| `-ir path` | 1 compiles | - | no effect |
| `-[no]keepobj[ects]` | 2 compiles | - | no effect |
| `-M` | 1 compiles, 1 without an object | - | no object |
| `-MM` | 1 compiles, 1 without an object | - | no object |
| `-MD` | 1 compiles | - | no effect |
| `-MMD` | 1 compiles | - | no effect |
| `-make` | 1 compiles, 1 without an object | - | no object |
| `-nofail` | 1 compiles | - | no effect |
| `-nolink` | 1 compiles | - | no effect |
| `-noprecompile` | 1 compiles | - | no effect |
| `-nosyspath` | 1 compiles | - | no effect |
| `-o file/dir` | 1 compiles, 1 without an object | - | no object |
| `-P` | 1 compiles, 1 without an object | - | no object |
| `-precompile file/dir` | 1 compiles, 1 without an object | - | no object |
| `-preprocess` | 1 compiles, 1 without an object | - | no object |
| `-prefix file` | 1 compiles | - | no effect |
| `-S` | 1 compiles, 1 without an object | - | no object |
| `-[no]stdinc` | 2 compiles | - | no effect |
| `-U+ / -u[ndefine] name` | 2 compiles | - | no effect |
| `-ansi keyword` | 4 compiles | - | no effect |
| `-ARM on/off` | 2 compiles | - | no effect |
| `-bool on/off` | 2 compiles | - | no effect |
| `-char keyword` | 2 compiles | - | no effect |
| `-Cpp_exceptions on/off` | 2 compiles | - | no effect |
| `-dialect / -lang keyword` | 4 compiles | - | no effect |
| `-enum keyword` | 2 compiles | - | no effect |
| `-for_scoping on/off` | 2 compiles | - | no effect |
| `-fl[ag] pragma` | 3 compiles | - | no effect |
| `-inline keyword[,...]` | 948 compiles | - | no effect |
| `-iso_templates on/off` | 2 compiles | - | no effect |
| `-[no]mapcr` | 2 compiles | - | no effect |
| `-msext keyword` | 2 compiles | - | no effect |
| `-[no]multibyte[aware]` | 2 compiles | - | no effect |
| `-once` | 1 compiles | - | no effect |
| `-pragma ...` | 2 compiles | M: -pragma inline_max_auto_size(32); S: -pragma inline_max_auto_size(32) | EXPANDS |
| `-r[equireprotos]` | 1 compiles | - | no effect |
| `-relax_pointers` | 1 compiles | - | no effect |
| `-RTTI on/off` | 2 compiles | - | no effect |
| `-stdkeywords on/off` | 2 compiles | - | no effect |
| `-str[ings] keyword[,...]` | 16 compiles | - | no effect |
| `-strict on/off` | 2 compiles | - | no effect |
| `-trigraphs on/off` | 2 compiles | - | no effect |
| `-wchar_t on/off` | 2 compiles | - | no effect |
| `-w[arn[ings]]` | 6 compiles | - | no effect |
| `-farcall on/off` | 2 compiles | - | no effect |
| `-fp keyword[,...]` | 2 compiles | - | no effect |
| `-profile` | 1 compiles | - | no effect |
| `-rostr / -readonlystrings` | 1 compiles | - | no effect |
| `-O` | 1 compiles | - | no effect |
| `-O+keyword[,...]` | 1 compiles | - | no effect |
| `-opt keyword[,...]` | 34 compiles | - | no effect |
| `-g` | 1 compiles | - | no effect |
| `-sym keyword[,...]` | 3 compiles | - | no effect |
| `-sdatathreshold short` | 3 compiles | - | no effect |
<!-- /options -->

## Structures and intrinsics

Ways to write or assemble the text, and the instruction intrinsics.

<!-- structures -->
240 rows, 0 untested: 225 no effect, 6 EXPANDS, 5 BINDS, 3 no object, 1 EXPANDS BINDS

| Item | Test | Result | Verdict |
| --- | --- | --- | --- |
| K&R definitions | 1 compiles | - | no effect |
| definitions behind the caller | 1 compiles | - | no effect |
| prototype static, definition without | 1 compiles | - | no effect |
| global functions | 1 compiles | - | no effect |
| asm volatile | 1 compiles | - | no effect |
| asm, `;` between the instructions | 1 compiles | - | no effect |
| asm block | 1 compiles | - | no effect |
| asm function | 1 compiles | - | no effect |
| statement expression ({ }) | 1 compiles | - | no effect |
| do { } while (0) in the body | 1 compiles | - | no effect |
| S as one comma expression | 1 compiles | S: yes; language 2 | EXPANDS |
| S as two small functions | 1 compiles | S: yes; language 2 | EXPANDS |
| M as three small functions | 1 compiles | M: yes; language 2 | EXPANDS |
| M with instruction intrinsics | 1 compiles | M: yes; language 2 | EXPANDS |
| M and S as macros | 1 compiles | M: yes; S: yes; language 2 | EXPANDS |
| string as __FUNCTION__ | 1 compiles | - | no effect |
| string in a static local | 1 compiles | - | no effect |
| string in a const array | 1 compiles | - | no effect |
| h with a prototype in static and none after | 1 compiles | - | no effect |
| h weak by pragma | 1 compiles | - | no effect |
| h named by asm("") | 1 compiles, 1 without an object | nt) asm("h"); # Error: ^^^ # ';' expected Errors caused tool to abort. | no object |
| typedef of the function type | 1 compiles | - | no effect |
| C++: member function in the class | 1 compiles | B13: yes; STR: yes; language 2 | BINDS |
| C++: friend in the class | 1 compiles | B13: yes; STR: yes; language 2 | BINDS |
| C++: function template | 1 compiles | B13: yes; language 4 | BINDS |
| C++: unnamed namespace | 1 compiles | - | no effect |
| C++: plain function | 1 compiles | - | no effect |
| C++ only inside a header, C after it | 1 compiles | B13: yes; STR: yes; language 2 | BINDS |
| C++: friend in the class, all of it C++ | 1 compiles | B13: yes; STR: yes; language 4 | BINDS |
| static functions in a header | 1 compiles | - | no effect |
| global functions in a header | 1 compiles | - | no effect |
| a .c file that includes another | 1 compiles | - | no effect |
| -prefix with a text header | 1 compiles | - | no effect |
| a header compiled first (.mch), -prefix | 1 compiles, 1 without an object | ; } # Error: ^ # undefined identifier 'I' Errors caused tool to abort. | no object |
| a header compiled first (.mch), prototypes in it | 1 compiles | - | no effect |
| a header compiled first (.mch), the limit's pragma in it | 1 compiles | - | no effect |
| the limit's pragma round them in a header | 1 compiles | M: yes; S: yes; language 2 | EXPANDS |
| -lang c++, extern "C" | 1 compiles | - | no effect |
| after another file in one process, the limit's pragma in that one | 1 compiles | - | no effect |
| after another file in one process, the keyword in that one | 1 compiles | - | no effect |
| after another file in one process, #pragma cplusplus on in that one | 1 compiles | - | no effect |
| file name .cpp | 1 compiles | - | no effect |
| file name .cp | 1 compiles | - | no effect |
| file name .pch as a source | 1 compiles, 1 without an object | or: ^ # illegal use of precompiled header Errors caused tool to abort. | no object |
| file name .C | 1 compiles | - | no effect |
| without -g | 1 compiles | - | no effect |
| the keyword (control) | 1 compiles | B13: yes; M: yes; S: yes; STR: yes; language 2 | EXPANDS BINDS |
| `__I_abs_d` | emits its own instruction only; its operands must be numbers for memory forms | 0 numbers; a variable as the last: taken | no effect |
| `__I_abs_s` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_add` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_add_d` | emits its own instruction only; its operands must be numbers for memory forms | 0 numbers; a variable as the last: taken | no effect |
| `__I_add_s` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_addi` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_addiu` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_addu` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_and` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_andi` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_break` | emits its own instruction only; its operands must be numbers for memory forms | 1 numbers; a variable as the last: refused | no effect |
| `__I_c0` | emits its own instruction only; its operands must be numbers for memory forms | 1 numbers; a variable as the last: refused | no effect |
| `__I_c1` | emits its own instruction only; its operands must be numbers for memory forms | 1 numbers; a variable as the last: refused | no effect |
| `__I_c2` | emits its own instruction only; its operands must be numbers for memory forms | 1 numbers; a variable as the last: refused | no effect |
| `__I_c3` | emits its own instruction only; its operands must be numbers for memory forms | 1 numbers; a variable as the last: refused | no effect |
| `__I_c_eq_d` | emits its own instruction only; its operands must be numbers for memory forms | 0 numbers; a variable as the last: taken | no effect |
| `__I_c_f_d` | emits its own instruction only; its operands must be numbers for memory forms | 0 numbers; a variable as the last: taken | no effect |
| `__I_c_le_d` | emits its own instruction only; its operands must be numbers for memory forms | 0 numbers; a variable as the last: taken | no effect |
| `__I_c_lt_d` | emits its own instruction only; its operands must be numbers for memory forms | 0 numbers; a variable as the last: taken | no effect |
| `__I_c_nge_d` | emits its own instruction only; its operands must be numbers for memory forms | 0 numbers; a variable as the last: taken | no effect |
| `__I_c_ngl_d` | emits its own instruction only; its operands must be numbers for memory forms | 0 numbers; a variable as the last: taken | no effect |
| `__I_c_ngle_d` | emits its own instruction only; its operands must be numbers for memory forms | 0 numbers; a variable as the last: taken | no effect |
| `__I_c_ngt_d` | emits its own instruction only; its operands must be numbers for memory forms | 0 numbers; a variable as the last: taken | no effect |
| `__I_c_ole_d` | emits its own instruction only; its operands must be numbers for memory forms | 0 numbers; a variable as the last: taken | no effect |
| `__I_c_olt_d` | emits its own instruction only; its operands must be numbers for memory forms | 0 numbers; a variable as the last: taken | no effect |
| `__I_c_seq_d` | emits its own instruction only; its operands must be numbers for memory forms | 0 numbers; a variable as the last: taken | no effect |
| `__I_c_sf_d` | emits its own instruction only; its operands must be numbers for memory forms | 0 numbers; a variable as the last: taken | no effect |
| `__I_c_ueq_d` | emits its own instruction only; its operands must be numbers for memory forms | 0 numbers; a variable as the last: taken | no effect |
| `__I_c_ule_d` | emits its own instruction only; its operands must be numbers for memory forms | 0 numbers; a variable as the last: taken | no effect |
| `__I_c_ult_d` | emits its own instruction only; its operands must be numbers for memory forms | 0 numbers; a variable as the last: taken | no effect |
| `__I_c_un_d` | emits its own instruction only; its operands must be numbers for memory forms | 0 numbers; a variable as the last: taken | no effect |
| `__I_cache` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_ceil_l_d` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_ceil_l_s` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_ceil_w_d` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_ceil_w_s` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_cfc1` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_cfc2` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_ctc1` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_ctc2` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_cvt_d_l` | emits its own instruction only; its operands must be numbers for memory forms | 0 numbers; a variable as the last: taken | no effect |
| `__I_cvt_d_s` | emits its own instruction only; its operands must be numbers for memory forms | 0 numbers; a variable as the last: taken | no effect |
| `__I_cvt_d_w` | emits its own instruction only; its operands must be numbers for memory forms | 0 numbers; a variable as the last: taken | no effect |
| `__I_cvt_l_d` | emits its own instruction only; its operands must be numbers for memory forms | 0 numbers; a variable as the last: taken | no effect |
| `__I_cvt_l_s` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_cvt_s_d` | emits its own instruction only; its operands must be numbers for memory forms | 0 numbers; a variable as the last: taken | no effect |
| `__I_cvt_s_l` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_cvt_s_w` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_cvt_w_d` | emits its own instruction only; its operands must be numbers for memory forms | 0 numbers; a variable as the last: taken | no effect |
| `__I_cvt_w_s` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_dadd` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_daddi` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_daddiu` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_daddu` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_ddiv` | emits its own instruction only; its operands must be numbers for memory forms | not with 0 to 4 numbers | no effect |
| `__I_ddivu` | emits its own instruction only; its operands must be numbers for memory forms | not with 0 to 4 numbers | no effect |
| `__I_div` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_div_d` | emits its own instruction only; its operands must be numbers for memory forms | 0 numbers; a variable as the last: taken | no effect |
| `__I_div_s` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_divu` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_dmfc0` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_dmfc1` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_dmove` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_dmtc0` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_dmtc1` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_dmult` | emits its own instruction only; its operands must be numbers for memory forms | not with 0 to 4 numbers | no effect |
| `__I_dmultu` | emits its own instruction only; its operands must be numbers for memory forms | not with 0 to 4 numbers | no effect |
| `__I_dneg` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_dnegu` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_dsll` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_dsll32` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_dsllv` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_dsra` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_dsra32` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_dsrav` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_dsrl` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_dsrl32` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_dsrlv` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_dsub` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_dsubu` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_eret` | emits its own instruction only; its operands must be numbers for memory forms | 0 numbers; a variable as the last: taken | no effect |
| `__I_floor_l_d` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_floor_l_s` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_floor_w_d` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_floor_w_s` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_lb` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_lbu` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_ld` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_ldc1` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_ldc2` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_ldc3` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_ldl` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_ldr` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_lh` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_lhu` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_ll` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_lld` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_lui` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_lw` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_lwc1` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_lwc2` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_lwc3` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_lwl` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_lwr` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_lwu` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_mfc0` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_mfc1` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_mfc2` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_mfc3` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_mfhi` | emits its own instruction only; its operands must be numbers for memory forms | 1 numbers; a variable as the last: refused | no effect |
| `__I_mflo` | emits its own instruction only; its operands must be numbers for memory forms | 1 numbers; a variable as the last: refused | no effect |
| `__I_mov_d` | emits its own instruction only; its operands must be numbers for memory forms | 0 numbers; a variable as the last: taken | no effect |
| `__I_mov_s` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_move` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_mtc0` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_mtc1` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_mtc2` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_mtc3` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_mthi` | emits its own instruction only; its operands must be numbers for memory forms | 1 numbers; a variable as the last: refused | no effect |
| `__I_mtlo` | emits its own instruction only; its operands must be numbers for memory forms | 1 numbers; a variable as the last: refused | no effect |
| `__I_mul_d` | emits its own instruction only; its operands must be numbers for memory forms | 0 numbers; a variable as the last: taken | no effect |
| `__I_mul_s` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_mult` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_multu` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_neg` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_neg_d` | emits its own instruction only; its operands must be numbers for memory forms | 0 numbers; a variable as the last: taken | no effect |
| `__I_neg_s` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_negu` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_nop` | emits its own instruction only; its operands must be numbers for memory forms | 0 numbers; a variable as the last: taken | no effect |
| `__I_nor` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_not` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_or` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_ori` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_rfe` | emits its own instruction only; its operands must be numbers for memory forms | 0 numbers; a variable as the last: taken | no effect |
| `__I_round_l_d` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_round_l_s` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_round_w_d` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_round_w_s` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_sb` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_sc` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_scd` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_sd` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_sdc1` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_sdc2` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_sdc3` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_sdl` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_sdr` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_sh` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_sll` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_sllv` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_slt` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_slti` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_sltiu` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_sltu` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_sra` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_srav` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_srl` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_srlv` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_sub` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_sub_d` | emits its own instruction only; its operands must be numbers for memory forms | 0 numbers; a variable as the last: taken | no effect |
| `__I_sub_s` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_subu` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_sw` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_swc0` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_swc1` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_swc2` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_swc3` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_swl` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_swr` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_syscall` | emits its own instruction only; its operands must be numbers for memory forms | 1 numbers; a variable as the last: refused | no effect |
| `__I_teq` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_teqi` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_tge` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_tgei` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_tgeiu` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_tgeu` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_tlbp` | emits its own instruction only; its operands must be numbers for memory forms | 0 numbers; a variable as the last: taken | no effect |
| `__I_tlbr` | emits its own instruction only; its operands must be numbers for memory forms | 0 numbers; a variable as the last: taken | no effect |
| `__I_tlbwi` | emits its own instruction only; its operands must be numbers for memory forms | 0 numbers; a variable as the last: taken | no effect |
| `__I_tlbwr` | emits its own instruction only; its operands must be numbers for memory forms | 0 numbers; a variable as the last: taken | no effect |
| `__I_tlt` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_tlti` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_tltiu` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_tltu` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_tne` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_tnei` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_trunc_l_d` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_trunc_l_s` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_trunc_w_d` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_trunc_w_s` | emits its own instruction only; its operands must be numbers for memory forms | 2 numbers; a variable as the last: refused | no effect |
| `__I_word` | emits its own instruction only; its operands must be numbers for memory forms | 1 numbers; a variable as the last: refused | no effect |
| `__I_xor` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
| `__I_xori` | emits its own instruction only; its operands must be numbers for memory forms | 3 numbers; a variable as the last: refused | no effect |
<!-- /structures -->

## Compiler builds

Every build under `tools/cc`.

<!-- builds -->
15 rows, 0 untested: 11 accepts the row, 4 refuses the row

| Item | Test | Result | Verdict |
| --- | --- | --- | --- |
| mwcps2-2.4-001213 | 8 forms | plain: refused; keyword: refused; `static inline` on h: refused; limit pragma round the callees: refused; always_inline on: refused; inline_max_size(32767): refused; weak: refused; friend in a C++ class: refused | refuses the row |
| mwcps2-3.0-011126 | 8 forms | plain: refused; keyword: refused; `static inline` on h: refused; limit pragma round the callees: refused; always_inline on: refused; inline_max_size(32767): refused; weak: refused; friend in a C++ class: refused | refuses the row |
| mwcps2-3.0.1-020123 | 8 forms | plain: refused; keyword: refused; `static inline` on h: refused; limit pragma round the callees: refused; always_inline on: refused; inline_max_size(32767): refused; weak: refused; friend in a C++ class: refused | refuses the row |
| mwcps2-3.0.1b103-040528 | 8 forms | plain: -; keyword: B13+M+S+STR; `static inline` on h: -; limit pragma round the callees: M+S; always_inline on: -; inline_max_size(32767): -; weak: -; friend in a C++ class: B13+STR | accepts the row |
| mwcps2-3.0.1b119-040914 | 8 forms | plain: -; keyword: B13+M+S+STR; `static inline` on h: -; limit pragma round the callees: M+S; always_inline on: -; inline_max_size(32767): -; weak: -; friend in a C++ class: B13+STR | accepts the row |
| mwcps2-3.0.1b44-030325 | 8 forms | plain: -; keyword: B13+M+S+STR; `static inline` on h: -; limit pragma round the callees: M+S; always_inline on: -; inline_max_size(32767): -; weak: -; friend in a C++ class: B13+STR | accepts the row |
| mwcps2-3.0.1b51-030512 | 8 forms | plain: -; keyword: B13+M+S+STR; `static inline` on h: -; limit pragma round the callees: M+S; always_inline on: -; inline_max_size(32767): -; weak: -; friend in a C++ class: B13+STR | accepts the row |
| mwcps2-3.0.1b74-030811 | 8 forms | plain: -; keyword: B13+M+S+STR; `static inline` on h: -; limit pragma round the callees: M+S; always_inline on: -; inline_max_size(32767): -; weak: -; friend in a C++ class: B13+STR | accepts the row |
| mwcps2-3.0.1b75-030916 | 8 forms | plain: -; keyword: B13+M+S+STR; `static inline` on h: -; limit pragma round the callees: M+S; always_inline on: -; inline_max_size(32767): -; weak: -; friend in a C++ class: B13+STR | accepts the row |
| mwcps2-3.0.1b87-031208 | 8 forms | plain: -; keyword: B13+M+S+STR; `static inline` on h: -; limit pragma round the callees: M+S; always_inline on: -; inline_max_size(32767): -; weak: -; friend in a C++ class: B13+STR | accepts the row |
| mwcps2-3.0.1b95-040309 | 8 forms | plain: -; keyword: B13+M+S+STR; `static inline` on h: -; limit pragma round the callees: M+S; always_inline on: -; inline_max_size(32767): -; weak: -; friend in a C++ class: B13+STR | accepts the row |
| mwcps2-3.0.3-020716 | 8 forms | plain: refused; keyword: refused; `static inline` on h: refused; limit pragma round the callees: refused; always_inline on: refused; inline_max_size(32767): refused; weak: refused; friend in a C++ class: refused | refuses the row |
| mwcps2-3.0b38-030307 | 8 forms | plain: -; keyword: B13+M+S+STR; `static inline` on h: -; limit pragma round the callees: M+S; always_inline on: -; inline_max_size(32767): -; weak: -; friend in a C++ class: B13+STR | accepts the row |
| mwcps2-3.0b50-030527 | 8 forms | plain: -; keyword: B13+M+S+STR; `static inline` on h: -; limit pragma round the callees: M+S; always_inline on: -; inline_max_size(32767): -; weak: -; friend in a C++ class: B13+STR | accepts the row |
| mwcps2-3.0b52-030722 | 8 forms | plain: -; keyword: B13+M+S+STR; `static inline` on h: -; limit pragma round the callees: M+S; always_inline on: -; inline_max_size(32767): -; weak: -; friend in a C++ class: B13+STR | accepts the row |
<!-- /builds -->

## Linker

Every option the linker prints, on an object without the keyword.

<!-- linker -->
46 rows, 0 untested: 43 no effect, 2 no object, 1 kept by the linker

| Item | Test | Result | Verdict |
| --- | --- | --- | --- |
| `-help [keyword[,...]]` | 1 compiles | - | no effect |
| `-version` | 1 compiles | - | no effect |
| `-timing` | 1 compiles | - | no effect |
| `-progress` | 1 compiles | - | no effect |
| `-v[erbose]` | 1 compiles | - | no effect |
| `-search` | 1 compiles | - | no effect |
| `-[no]wraplines` | 2 compiles | - | no effect |
| `-maxerrors max` | 1 compiles | - | no effect |
| `-maxwarnings max` | 1 compiles | - | no effect |
| `-msgstyle keyword` | 1 compiles | - | no effect |
| `-[no]stderr` | 2 compiles | - | no effect |
| `-dis[assemble]` | 1 compiles, 1 without an object | - | no object |
| `-L+ / -l path` | 1 compiles | - | no effect |
| `-lr path` | 1 compiles | - | no effect |
| `-l+file` | 1 compiles | - | no effect |
| `-[no]defaults` | 2 compiles | - | no effect |
| `-nofail` | 1 compiles | - | no effect |
| `-[no]stdlib` | 2 compiles | - | no effect |
| `-S` | 1 compiles, 1 without an object | - | no object |
| `-Cpp_exceptions on/off` | 2 compiles | - | no effect |
| `-dialect / -lang keyword` | 2 compiles | - | no effect |
| `-[no]dead[strip]` | 2 compiles | - | no effect |
| `-force_active` | 1 compiles | - | no effect |
| `-keep[local] on/off` | 2 compiles | - | no effect |
| `-m[ain] symbol` | 1 compiles | - | no effect |
| `-map [keyword[,...]]` | 2 compiles | - | no effect |
| `-noinhibit-exec /` | 1 compiles | - | no effect |
| `-romaddr` | 1 compiles | - | no effect |
| `-srec` | 1 compiles | - | no effect |
| `-sreceol keyword` | 1 compiles | - | no effect |
| `-sreclength length` | 1 compiles | - | no effect |
| `-stacksize` | 1 compiles | - | no effect |
| `-o file` | 1 compiles | - | no effect |
| `-show keyword[,...]` | 1 compiles | - | no effect |
| `-application` | 1 compiles | - | no effect |
| `-library` | 1 compiles | - | no effect |
| `-partial` | 1 compiles | - | no effect |
| `-heapsize long` | 1 compiles | - | no effect |
| `-sdatathreshold short` | 2 compiles | - | no effect |
| `-stacksize long` | 1 compiles | - | no effect |
| `-og / -overlaygroup` | 1 compiles | - | no effect |
| `-ol / -overlay name` | 1 compiles | - | no effect |
| `-g` | 1 compiles | - | no effect |
| `-sym keyword[,...]` | 3 compiles | - | no effect |
| `-w[arn[ings]]` | 2 compiles | - | no effect |
| the keyword's object (control) | 1 link | h LOPROC, | kept by the linker |
<!-- /linker -->

## The game's sources

The candidate texts against the image: bytes of every function (relocations masked), bindings, order of the functions, `@STRING@` names. A row other than `as written` names only what that change breaks.

<!-- files -->
37 rows, 0 untested: 19 equal, 17 breaks, 1 listed below

| Item | Test | Result | Verdict | Types in `.debug` |
| --- | --- | --- | --- | --- |
| SfxMng.c | as written | bytes, bindings and order equal | equal |  |
| SfxCommon.c | as written | bytes, bindings and order equal | equal |  |
| SfxDraw.c | as written | bytes, bindings and order equal | equal |  |
| SfxFlicker.c | as written | bytes, bindings and order equal | equal |  |
| SfxDomanString.c | as written | bytes, bindings and order equal | equal |  |
| PtclMng.c | as written | bytes, bindings and order equal | equal |  |
| SfxFormat.c | as written | bytes, bindings and order equal | equal |  |
| Rta.c | as written | bytes, bindings and order equal | equal |  |
| DrawOT.c | as written | bytes, bindings and order equal | equal |  |
| SfxFormat.c | no keyword | binding: erp_seo, erp_sei, erp_eo, erp_ei and 23 more; order: function order | breaks |  |
| SfxFormat.c | no keyword, the limit raised for the file | binding: erp_seo, erp_sei, erp_eo, erp_ei and 23 more; order: function order | breaks |  |
| SfxFormat.c | `static inline` | binding: erp_seo, erp_sei, erp_eo, erp_ei and 23 more | breaks |  |
| SfxFormat.c | no keyword, each function a friend in a C++ class, #pragma cplusplus on and off round it | bytes, bindings and order equal | equal |  |
| Rta.c | no keyword | bytes: RhrCheckHit; string: @STRING@RtaMemAlloc__FUi | breaks |  |
| Rta.c | no keyword, the limit raised for the file | bytes: RtaMng_GetRtaParamFromObjectId_R, RtaMngSetMat; string: @STRING@RtaMemAlloc__FUi | breaks |  |
| Rta.c | `static inline` | string: @STRING@RtaMemAlloc__FUi | breaks |  |
| Rta.c | no keyword, each function a friend in a C++ class, #pragma cplusplus on and off round it | bytes, bindings and order equal | equal |  |
| SFX_MUL_MATRIX, 6 files | no keyword | SfxMng.c: _SubFunc_Plume_Move, __SFXMNG_Ground_Act, __SFXMNG_Ground_Init, __SFXMNG_CallSfx_Act, __SFXMNG_CallEmitter_Act, __SFXMNG_Default2_Act, __SFXMNG_Default_Act; SfxCommon.c: SfxCalc_MakeMatrix_SPYRT, SfxCalc_MakeRotTransMatrix_I; SfxDraw.c: SfxDraw_DrawSprite_Wld2Pt, SfxDraw_DrawSprite_Wld2, SfxDraw_DrawSprite_Wld; SfxFlicker.c: _DrawFanCircle_3D_YAxis, _DrawFanCircle_3D; SfxDomanString.c: SfxDomanString_Draw; PtclMng.c: _Model2_SetMdlParamToMdlMng, __SFX_ActModel2, __SFX_InitModel2, __SFX_ActPlume, __SFX_InitPlume, _SubFunc_Plume_Move, __SFX_ActAnimSprite2, __SFX_InitAnimSprite2, __SFX_ActAnimSprite, __SFX_InitAnimSprite, __SFX_InitConnectedSprite, __SFX_ActTracer, __SFX_InitTracer, __SFX_InitDistortion, __SFX_ActSprite2, __SFX_ActSprite, __SFX_InitSprite, _SetMdlParamToMdlMng, __SFX_InitDefault | breaks | not this form: it adds a type the image lacks in SfxFileIO.c, SfxPLight.c, SfxScriptIF.c |
| SFX_MUL_MATRIX, 6 files | `inline` alone | every function as with the keyword | equal | silent |
| SFX_MUL_MATRIX, 6 files | no keyword, #pragma push, inline_max_auto_size(32), pop round it | every function as with the keyword | equal | not this form: it adds a type the image lacks in SfxFileIO.c, SfxPLight.c, SfxScriptIF.c |
| SFX_MUL_MATRIX, 6 files | no keyword, a friend in a C++ class, #pragma cplusplus on and off round it | every function as with the keyword | equal | silent |
| SFX_MUL_MATRIX, 6 files | no keyword, the limit's pragma without pop | SfxMng.c: __SFXMNG_DmyPolyHoming_Init, __SFXMNG_Plume_Init, __SFXMNG_WhirlPool_Init, __SFXMNG_Ground_Init, __SFXMNG_WolfCard_Init, __SFXMNG_Karyu_Init, __SFXMNG_PLight_Init, __SFXMNG_SE_Init, __SFXMNG_Spirit_Init, __SFXMNG_HitObject_Init, __SFXMNG_CallSfx_Init, __SFXMNG_CallEmitter_Init, __SFXMNG_Default2_Init, __SFXMNG_Default_Init, SfxMng_EnableAction, SfxMng_EnableDraw; SfxDraw.c: SfxDraw_DrawIndexedPrimitive3, SfxDraw_DrawIndexedPrimitive2, SfxDraw_DrawSprite_Wld2Pt, SfxDraw_DrawSprite_Wld2, SfxDraw_DrawSprite_Wld, SfxDraw_DrawSprite_Scr; SfxDomanString.c: SfxDomanString_Draw; PtclMng.c: __SFX_InitModel2, __SFX_InitPlume, __SFX_InitFireFly, __SFX_InitAnimSprite2, __SFX_InitAnimSprite, __SFX_InitConnectedSprite, __SFX_InitTracer, __SFX_DrawDistortion, __SFX_InitDistortion, __SFX_InitSprite2, __SFX_InitSprite, __SFX_InitDefault, _SfxFreeIndex, PtclMng_SfxCreate | breaks | not this form: it adds a type the image lacks in SfxFileIO.c, SfxPLight.c, SfxScriptIF.c |
| SFX_MUL_MATRIX, SfxDraw.c and SfxFlicker.c | macro: 343 forms | 0 equal; the nearest breaks SfxDraw_DrawSprite_Wld2Pt, SfxDraw_DrawSprite_Wld2, SfxDraw_DrawSprite_Wld | breaks |  |
| SFX_MUL_MATRIX, SfxDraw.c and SfxFlicker.c | macro with a block and locals: 1 forms | 0 equal; the nearest breaks SfxDraw_DrawSprite_Wld2Pt, SfxDraw_DrawSprite_Wld2, SfxDraw_DrawSprite_Wld | breaks |  |
| SFX_MUL_MATRIX, SfxDraw.c and SfxFlicker.c | macro with do while: 1 forms | 0 equal; the nearest breaks SfxDraw_DrawSprite_Wld2Pt, SfxDraw_DrawSprite_Wld2, SfxDraw_DrawSprite_Wld | breaks |  |
| SFX_MUL_MATRIX, SfxDraw.c and SfxFlicker.c | macro with ({ }): 1 forms | 0 equal; the nearest breaks SfxDraw_DrawSprite_Wld2Pt, SfxDraw_DrawSprite_Wld2, SfxDraw_DrawSprite_Wld | breaks |  |
| SFX_MUL_MATRIX, SfxDraw.c and SfxFlicker.c | split into functions: 730 forms | 0 equal; the nearest breaks SfxDraw_DrawSprite_Wld2Pt, SfxDraw_DrawSprite_Wld2, SfxDraw_DrawSprite_Wld, _DrawFanCircle_3D_YAxis, _DrawFanCircle_3D | breaks |  |
| SfxFlicker.c, `@<n>` | the keyword | steps of the image/ours: 7/7 32/32 14/14 36/36 | equal |  |
| SfxFlicker.c, `@<n>` | the pragma | steps of the image/ours: 7/7 32/32 14/14 36/36 | equal |  |
| SfxFlicker.c, `@<n>` | macro with ({ }) | steps of the image/ours: 7/7 32/50 14/14 36/54 | breaks |  |
| SfxFlicker.c, `@<n>` | macro with do while | steps of the image/ours: 7/7 32/58 14/14 36/62 | breaks |  |
| SfxFlicker.c, `@<n>` | macro with a block and locals | steps of the image/ours: 7/7 32/50 14/14 36/54 | breaks |  |
| SfxFlicker.c, `@<n>` | macro | steps of the image/ours: 7/7 32/44 14/14 36/48 | breaks |  |
| SfxCommon.h | the keyword: the objects of the other landed game sources | all equal | equal |  |
| SfxCommon.h | the pragma: the objects of the other landed game sources | all equal | equal |  |
| DrawOT.c | its own product | no keyword and no pragma in the file | equal |  |
| every game source and header | search for the keyword | Rta.c, SfxCommon.h, SfxDraw.c, SfxFormat.c | listed below |  |
<!-- /files -->

## Case E: `GetAlpha`

`_MakePacket_DrawSprite` and `_MakePacket_DrawSprite2` hold the choice of the
blending register, and behind its last case they copy `__FILE__` to a buffer in
the frame and report "Undefined Blending" with line 1224: the message macro's
text, in a function both expand. The macro's buffer is a `char[256]`. The image's
`.debug` lists one such type for the file, the one of `_MakePacket_SetBlend`,
which has a message of its own; and it lists no `szFile` among the locals of the
two users. A plain function adds the type, a macro adds the type and the local to
each user, a buffer without a type entry (a compound literal, `__alloca`) changes
the bytes. One typedef for the buffer of every message would hide it here, and
is refuted by `SfxMng.c` and `PtclMng.c`, where the image has one entry a message.
Each row compiles `SfxDraw.c` (the typedef's row every file that includes
`SfxCommon.h`) and compares bytes, bindings, order, strings, the type lists and
each function's locals with the image.

The name `GetAlpha` is derived. That it is one function and not two is not shown.

<!-- alpha -->
27 rows, 0 untested: 25 breaks, 2 equal

| Item | Test | Result | Verdict |
| --- | --- | --- | --- |
| GetAlpha | `static inline`, as landed | nothing differs | equal |
| GetAlpha | `inline` alone | string: @STRING@GetAlpha__FUi, @STRING@GetAlpha__FUi@0 | breaks |
| GetAlpha | plain `static` | types the image lacks: char[256] | breaks |
| GetAlpha | global | types the image lacks: char[256] | breaks |
| GetAlpha | plain, a prototype first | types the image lacks: char[256] | breaks |
| GetAlpha | plain, behind its users, a prototype first | types the image lacks: char[256] | breaks |
| GetAlpha | plain, the parameter declared the old way | types the image lacks: char[256] | breaks |
| GetAlpha | plain, the message in the `default` of the `switch` | types the image lacks: char[256] | breaks |
| GetAlpha | plain, one variable for the result | types the image lacks: char[256] | breaks |
| GetAlpha | plain, the message in a second plain function | types the image lacks: char[256] | breaks |
| GetAlpha | no message | bytes: _MakePacket_DrawSprite2, _MakePacket_DrawSprite | breaks |
| GetAlpha | plain, the buffer of a typedef of its own | types the image lacks: char[256] | breaks |
| GetAlpha | plain, the buffer `static` | bytes: _MakePacket_DrawSprite2, _MakePacket_DrawSprite; types the image lacks: char[256]; locals: _MakePacket_DrawSprite2 has szFile | breaks |
| GetAlpha | plain, the buffer in a record | types the image lacks: char[256], struct without a tag | breaks |
| GetAlpha | plain, the buffer of two dimensions | types the image lacks: char[1][256], char[256] | breaks |
| GetAlpha | plain, the buffer `unsigned char` | types the image lacks: unsigned char[256] | breaks |
| GetAlpha | plain, the buffer 16 quadwords | types the image lacks: mw_a510_128bit[16] | breaks |
| GetAlpha | plain, the buffer 4 matrices | types the image lacks: float[4][4][4] | breaks |
| GetAlpha | plain, the buffer a compound literal | bytes: _MakePacket_DrawSprite2, _MakePacket_DrawSprite | breaks |
| GetAlpha | plain, the buffer a compound literal of the path | bytes: _MakePacket_DrawSprite2, _MakePacket_DrawSprite | breaks |
| GetAlpha | plain, the buffer from __alloca | bytes: _MakePacket_DrawSprite2, _MakePacket_DrawSprite | breaks |
| GetAlpha | a macro, ({ }) | types the image lacks: char[256] (2 times); locals: _MakePacket_DrawSprite2 has uiAlpha, szFile, _MakePacket_DrawSprite has uiAlpha, szFile | breaks |
| GetAlpha | a macro, do while | types the image lacks: char[256] (2 times); locals: _MakePacket_DrawSprite2 has uiAlpha, szFile, _MakePacket_DrawSprite has uiAlpha, szFile | breaks |
| GetAlpha | written out at both uses | types the image lacks: char[256] (2 times); locals: _MakePacket_DrawSprite2 has uiAlpha, szFile, _MakePacket_DrawSprite has uiAlpha, szFile | breaks |
| GetAlpha | plain, the buffer of the message macro of one typedef | PtclMng.c: types missing: char[256] (6 times); SfxMng.c: types missing: char[256] (8 times) | breaks |
| GetAlpha | a friend in a C++ class, #pragma cplusplus on and off round it | string: @STRING@GetAlpha__FUi, @STRING@GetAlpha__FUi@0 | breaks |
| GetAlpha | plain, a #pragma round it: 188 switches, on and off | equal with: sym off | equal |
<!-- /alpha -->

## Case F: `RhrCheckHitParam`

The one case whose bytes are not `aug2`'s. `RhrCheckHit` has the same instructions
in `jpn` and `aug2`, and in `aug2` a plain function that calls one plain function a shape
gives them. But there `GetMdlObjWMat` and `GetDist_` are functions of other files. In
`jpn` they are static functions of `Rta.c`; its other functions have them expanded and
`RhrCheckHit` calls them. So the helper was expanded and its own calls were not.

The compiler refuses a plain helper at every pass, because the size it counts includes
all that could be expanded below it. A function with the keyword is taken in the
last pass whatever its size (0x4677ad to 0x4677be), and its calls stay. The rules are
written out in `docs/DECISIONS.md`, "`jpn` on `main`, held by one function". The row with
`inline_bottom_up_once off` turns that rule off, and the helper is refused.

Each row compiles `Rta.c` as `jpn`'s text against the Japanese ELF and as `aug2`'s
against the preview build. The last column compares `aug2`'s types, for the rows whose
`jpn` bytes are equal and for the two plain forms. "Equal, refused": equal in all that is
compared, and a construct the rules refuse. The declaration in a block and the pragma pair are
refuted here by the types; with the parameter cast from `unsigned char *` and the
SDK's types for the locals they would add none, and then only the rules refuse them.

<!-- hit -->
46 rows, 0 untested: 43 breaks, 2 equal, 1 equal, refused

| Item | Test | Result | Verdict | Types in `.debug` |
| --- | --- | --- | --- | --- |
| RhrCheckHitParam | `static inline`, as landed | jpn: all 16 functions equal; aug2: bytes, bindings and order equal | equal | silent |
| RhrCheckHitParam | `inline` alone | jpn: all 16 functions equal; aug2: bytes, bindings and order equal | equal | silent |
| RhrCheckHitParam | plain `static` | jpn: RhrCheckHit 348 bytes, want 668; differ: RhrCheckHit; aug2: bytes: RhrCheckHit | breaks | not this form: it adds a type the image lacks in Rta.c |
| RhrCheckHitParam | plain, not static | jpn: RhrCheckHit 348 bytes, want 668; differ: RhrCheckHit; aug2: bytes: RhrCheckHit | breaks |  |
| RhrCheckHitParam | written out in the caller | jpn: RhrCheckHit 788 bytes, want 668; differ: RhrCheckHit; aug2: bytes: RhrCheckHit | breaks |  |
| RhrCheckHitParam | a macro | jpn: RhrCheckHit 788 bytes, want 668; differ: RhrCheckHit; aug2: bytes: RhrCheckHit | breaks |  |
| RhrCheckHitParam | one plain function a shape | jpn: RhrCheckHit 348 bytes, want 668; differ: RhrCheckHit; aug2: bytes, bindings and order equal | breaks | not this form: it adds a type the image lacks in Rta.c |
| RhrCheckHitParam | one function a shape, the keyword on these | jpn: RhrCheckHit 348 bytes, want 668; differ: RhrCheckHit; aug2: bytes, bindings and order equal | breaks |  |
| RhrCheckHitParam | one plain function a shape, the keyword on the helper | jpn: RhrCheckHit 444 bytes, want 668; differ: RhrCheckHit; aug2: bytes, bindings and order equal | breaks |  |
| RhrCheckHitParam | one function a shape, the keyword on all three | jpn: RhrCheckHit 444 bytes, want 668; differ: RhrCheckHit; aug2: bytes, bindings and order equal | breaks |  |
| RhrCheckHitParam | `static inline`, the compiler's last-pass rule off: #pragma inline_bottom_up_once off | jpn: RhrCheckHit 348 bytes, want 668; differ: RhrCheckHit; aug2: bytes, bindings and order equal | breaks |  |
| RhrCheckHitParam | one plain function a shape, #pragma inline_depth(0) | jpn: RhrCheckHit 348 bytes, want 668; differ: RhrCheckHit, RtaMngSetMat, RtaMngUpdate_CalcRta, RtaMngMakeRtaData, RtaMngInit; aug2: bytes: RhrCheckHit, RtaMngSetMat, RtaMngUpdate_CalcRta, RtaMngMakeRtaData and 1 more | breaks |  |
| RhrCheckHitParam | one plain function a shape, #pragma inline_depth(1) | jpn: RhrCheckHit 348 bytes, want 668; differ: RhrCheckHit; aug2: bytes: RhrCheckHit | breaks |  |
| RhrCheckHitParam | one plain function a shape, #pragma inline_depth(2) | jpn: RhrCheckHit 348 bytes, want 668; differ: RhrCheckHit; aug2: bytes, bindings and order equal | breaks |  |
| RhrCheckHitParam | one plain function a shape, #pragma inline_depth(3) | jpn: RhrCheckHit 348 bytes, want 668; differ: RhrCheckHit; aug2: bytes, bindings and order equal | breaks |  |
| RhrCheckHitParam | one plain function a shape, #pragma inline_depth(4) | jpn: RhrCheckHit 348 bytes, want 668; differ: RhrCheckHit; aug2: bytes, bindings and order equal | breaks |  |
| RhrCheckHitParam | one plain function a shape, #pragma inline_depth(5) | jpn: RhrCheckHit 348 bytes, want 668; differ: RhrCheckHit; aug2: bytes, bindings and order equal | breaks |  |
| RhrCheckHitParam | one plain function a shape, #pragma inline_depth(6) | jpn: RhrCheckHit 348 bytes, want 668; differ: RhrCheckHit; aug2: bytes, bindings and order equal | breaks |  |
| RhrCheckHitParam | one plain function a shape, #pragma inline_depth(7) | jpn: RhrCheckHit 348 bytes, want 668; differ: RhrCheckHit; aug2: bytes, bindings and order equal | breaks |  |
| RhrCheckHitParam | one plain function a shape, #pragma inline_depth(8) | jpn: RhrCheckHit 348 bytes, want 668; differ: RhrCheckHit; aug2: bytes, bindings and order equal | breaks |  |
| RhrCheckHitParam | one plain function a shape, #pragma inline_max_size(64) | jpn: RhrCheckHit 348 bytes, want 668; differ: RhrCheckHit, RtaMngUpdate_CalcRta; aug2: bytes: RhrCheckHit | breaks |  |
| RhrCheckHitParam | one plain function a shape, #pragma inline_max_size(128) | jpn: RhrCheckHit 348 bytes, want 668; differ: RhrCheckHit; aug2: bytes: RhrCheckHit | breaks |  |
| RhrCheckHitParam | one plain function a shape, #pragma inline_max_size(200) | jpn: RhrCheckHit 348 bytes, want 668; differ: RhrCheckHit; aug2: bytes: RhrCheckHit | breaks |  |
| RhrCheckHitParam | one plain function a shape, #pragma inline_max_size(256) | jpn: RhrCheckHit 348 bytes, want 668; differ: RhrCheckHit; aug2: bytes, bindings and order equal | breaks |  |
| RhrCheckHitParam | one plain function a shape, #pragma inline_max_size(300) | jpn: RhrCheckHit 348 bytes, want 668; differ: RhrCheckHit; aug2: bytes, bindings and order equal | breaks |  |
| RhrCheckHitParam | one plain function a shape, #pragma inline_max_size(400) | jpn: RhrCheckHit 788 bytes, want 668; differ: RhrCheckHit; aug2: bytes, bindings and order equal | breaks |  |
| RhrCheckHitParam | one plain function a shape, #pragma inline_max_size(1000) | jpn: RhrCheckHit 788 bytes, want 668; differ: RhrCheckHit; aug2: bytes, bindings and order equal | breaks |  |
| RhrCheckHitParam | plain `static`, inline_max_auto_size(200), #pragma inline_depth(0) | jpn: RhrCheckHit 348 bytes, want 668; differ: RhrCheckHit, RtaMngSetMat, RtaMngUpdate_CalcRta, RtaMngMakeRtaData, RtaMngInit; aug2: bytes: RhrCheckHit, RtaMngSetMat, RtaMngUpdate_CalcRta, RtaMngMakeRtaData and 1 more | breaks |  |
| RhrCheckHitParam | plain `static`, inline_max_auto_size(200), #pragma inline_depth(1) | jpn: RhrCheckHit 348 bytes, want 668; differ: RhrCheckHit, RtaMng_GetRtaParamFromObjectId_R; aug2: bytes: RtaMng_GetRtaParamFromObjectId_R, RtaMngSetMat | breaks |  |
| RhrCheckHitParam | plain `static`, inline_max_auto_size(200), #pragma inline_depth(2) | jpn: RhrCheckHit 348 bytes, want 668; differ: RhrCheckHit, RtaMng_GetRtaParamFromObjectId_R, RtaMngSetMat; aug2: bytes: RtaMng_GetRtaParamFromObjectId_R, RtaMngSetMat | breaks |  |
| RhrCheckHitParam | plain `static`, inline_max_auto_size(200), #pragma inline_depth(3) | jpn: RhrCheckHit 348 bytes, want 668; differ: RhrCheckHit, RtaMng_GetRtaParamFromObjectId_R, RtaMngSetMat; aug2: bytes: RtaMng_GetRtaParamFromObjectId_R, RtaMngSetMat | breaks |  |
| RhrCheckHitParam | plain `static`, inline_max_auto_size(200), #pragma inline_depth(4) | jpn: RhrCheckHit 348 bytes, want 668; differ: RhrCheckHit, RtaMng_GetRtaParamFromObjectId_R, RtaMngSetMat; aug2: bytes: RtaMng_GetRtaParamFromObjectId_R, RtaMngSetMat | breaks |  |
| RhrCheckHitParam | plain `static`, inline_max_auto_size(200), #pragma inline_depth(5) | jpn: RhrCheckHit 348 bytes, want 668; differ: RhrCheckHit, RtaMng_GetRtaParamFromObjectId_R, RtaMngSetMat; aug2: bytes: RtaMng_GetRtaParamFromObjectId_R, RtaMngSetMat | breaks |  |
| RhrCheckHitParam | plain `static`, inline_max_auto_size(200), #pragma inline_depth(6) | jpn: RhrCheckHit 348 bytes, want 668; differ: RhrCheckHit, RtaMng_GetRtaParamFromObjectId_R, RtaMngSetMat; aug2: bytes: RtaMng_GetRtaParamFromObjectId_R, RtaMngSetMat | breaks |  |
| RhrCheckHitParam | plain `static`, inline_max_auto_size(200), #pragma inline_depth(7) | jpn: RhrCheckHit 348 bytes, want 668; differ: RhrCheckHit, RtaMng_GetRtaParamFromObjectId_R, RtaMngSetMat; aug2: bytes: RtaMng_GetRtaParamFromObjectId_R, RtaMngSetMat | breaks |  |
| RhrCheckHitParam | plain `static`, inline_max_auto_size(200), #pragma inline_depth(8) | jpn: RhrCheckHit 348 bytes, want 668; differ: RhrCheckHit, RtaMng_GetRtaParamFromObjectId_R, RtaMngSetMat; aug2: bytes: RtaMng_GetRtaParamFromObjectId_R, RtaMngSetMat | breaks |  |
| RhrCheckHitParam | plain `static`, inline_max_auto_size(200), #pragma inline_max_size(64) | jpn: RhrCheckHit 348 bytes, want 668; differ: RhrCheckHit, RtaMngUpdate_CalcRta; aug2: bytes: RhrCheckHit | breaks |  |
| RhrCheckHitParam | plain `static`, inline_max_auto_size(200), #pragma inline_max_size(128) | jpn: RhrCheckHit 348 bytes, want 668; differ: RhrCheckHit, RtaMng_GetRtaParamFromObjectId_R; aug2: bytes: RhrCheckHit, RtaMng_GetRtaParamFromObjectId_R | breaks |  |
| RhrCheckHitParam | plain `static`, inline_max_auto_size(200), #pragma inline_max_size(200) | jpn: RhrCheckHit 348 bytes, want 668; differ: RhrCheckHit, RtaMng_GetRtaParamFromObjectId_R; aug2: bytes: RhrCheckHit, RtaMng_GetRtaParamFromObjectId_R | breaks |  |
| RhrCheckHitParam | plain `static`, inline_max_auto_size(200), #pragma inline_max_size(256) | jpn: RhrCheckHit 348 bytes, want 668; differ: RhrCheckHit, RtaMng_GetRtaParamFromObjectId_R, RtaMngSetMat; aug2: bytes: RtaMng_GetRtaParamFromObjectId_R, RtaMngSetMat | breaks |  |
| RhrCheckHitParam | plain `static`, inline_max_auto_size(200), #pragma inline_max_size(300) | jpn: RhrCheckHit 348 bytes, want 668; differ: RhrCheckHit, RtaMng_GetRtaParamFromObjectId_R, RtaMngSetMat; aug2: bytes: RtaMng_GetRtaParamFromObjectId_R, RtaMngSetMat | breaks |  |
| RhrCheckHitParam | plain `static`, inline_max_auto_size(200), #pragma inline_max_size(400) | jpn: RhrCheckHit 788 bytes, want 668; differ: RhrCheckHit, RtaMng_GetRtaParamFromObjectId_R, RtaMngSetMat; aug2: bytes: RtaMng_GetRtaParamFromObjectId_R, RtaMngSetMat, RtaMngUpdate_CalcRta | breaks |  |
| RhrCheckHitParam | plain `static`, inline_max_auto_size(200), #pragma inline_max_size(1000) | jpn: RhrCheckHit 788 bytes, want 668; differ: RhrCheckHit, RtaMng_GetRtaParamFromObjectId_R, RtaMngSetMat, RtaMngUpdate_CalcRta; aug2: bytes: RtaMng_GetRtaParamFromObjectId_R, RtaMngSetMat, RtaMngUpdate_CalcRta | breaks |  |
| RhrCheckHitParam | one plain function a shape, the two called functions declared again in its block | jpn: all 16 functions equal; aug2: bytes, bindings and order equal | breaks | not this form: it adds a type the image lacks in Rta.c |
| RhrCheckHitParam | one plain function a shape, #pragma inline_bottom_up off, inline_depth(2) | jpn: all 16 functions equal; aug2: bytes, bindings and order equal | breaks | not this form: it adds a type the image lacks in Rta.c |
| RhrCheckHitParam | a friend in a C++ class, #pragma cplusplus on and off round it | jpn: all 16 functions equal; aug2: bytes, bindings and order equal | equal, refused | silent |
<!-- /hit -->

## Cases G and H: `SetMdlObjWMat` and `GetWindVec`

Two helpers of `Rta.c` (names derived) that their callers expand. Each bytes row below
says that the helper keeps a value in a local of its own. In `SetMdlObjWMat` it is a pointer
made once from the handle: without it, or with an integer in its place, `RtaMngSetMat` and
`RtaMngUpdate_CalcRta` differ in all five images. In `GetWindVec` it is what
`GetFirstBlastDir` returns, for which the image's `Blast.c` records `BLAST_MNG *`. The sibling
`GetMdlObjWMat` has the local `struct _mdlmng *pMdlMng` in the image's `rta_util.c`.

Written with its type, each local brings types the image does not list for `Rta.c`, 14 and
1, in every form but the keyword's, the two `#pragma` constructions', and one: a local of
another type that is cast back to the record at each use. That form exists only to keep
the record out of `.debug`; no programmer writes it and the rules refuse it
(`docs/DECISIONS.md`, "`SetMdlObjWMat` and `GetWindVec` are the 32nd and 33rd `inline`
definitions").

Each row compiles `Rta.c` for all five targets, `pal` with its own build of the compiler
(3.0b52), and compares `aug2`'s bytes, bindings, order, types and locals and the other
four's bytes.

<!-- typed -->
66 rows, 0 untested: 54 breaks, 4 equal, 4 equal, refused, 4 fits, refused: a crutch

| Item | Test | Result | Verdict |
| --- | --- | --- | --- |
| SetMdlObjWMat | `static inline`, as landed | nothing differs | equal |
| SetMdlObjWMat | `inline` alone | nothing differs | equal |
| SetMdlObjWMat | plain `static` | types the image lacks: [2]*struct:448, [32]struct:48, float[3], int[10] and 10 more | breaks |
| SetMdlObjWMat | not static | types the image lacks: [2]*struct:448, [32]struct:48, float[3], int[10] and 10 more | breaks |
| SetMdlObjWMat | plain, a prototype first | types the image lacks: [2]*struct:448, [32]struct:48, float[3], int[10] and 10 more | breaks |
| SetMdlObjWMat | plain, behind its users | types the image lacks: [2]*struct:448, [32]struct:48, float[3], int[10] and 10 more | breaks |
| SetMdlObjWMat | plain, at the end of the file | types the image lacks: [2]*struct:448, [32]struct:48, float[3], int[10] and 10 more | breaks |
| SetMdlObjWMat | plain, the local `register` | types the image lacks: [2]*struct:448, [32]struct:48, float[3], int[10] and 10 more | breaks |
| SetMdlObjWMat | plain, the local `const` | types the image lacks: [2]*struct:448, [32]struct:48, float[3], int[10] and 10 more | breaks |
| SetMdlObjWMat | plain, the local set in a statement of its own | types the image lacks: [2]*struct:448, [32]struct:48, float[3], int[10] and 10 more | breaks |
| SetMdlObjWMat | plain, the local in a block behind the test | bytes: RtaMngSetMat, RtaMngUpdate_CalcRta; usa: RtaMngSetMat, RtaMngUpdate_CalcRta; pal: RtaMngSetMat, RtaMngUpdate_CalcRta; jpn: RtaMngSetMat, RtaMngUpdate_CalcRta; kor: RtaMngSetMat, RtaMngUpdate_CalcRta | breaks |
| SetMdlObjWMat | plain, no local, parameters in the order mdl_handle, object_id, buf_id, mat | bytes: RtaMngSetMat, RtaMngUpdate_CalcRta; usa: RtaMngSetMat, RtaMngUpdate_CalcRta; pal: RtaMngSetMat, RtaMngUpdate_CalcRta; jpn: RtaMngSetMat, RtaMngUpdate_CalcRta; kor: RtaMngSetMat, RtaMngUpdate_CalcRta | breaks |
| SetMdlObjWMat | plain, no local, parameters in the order mdl_handle, object_id, mat, buf_id | bytes: RtaMngSetMat, RtaMngUpdate_CalcRta; usa: RtaMngSetMat, RtaMngUpdate_CalcRta; pal: RtaMngSetMat, RtaMngUpdate_CalcRta; jpn: RtaMngSetMat, RtaMngUpdate_CalcRta; kor: RtaMngSetMat, RtaMngUpdate_CalcRta | breaks |
| SetMdlObjWMat | plain, no local, parameters in the order mdl_handle, buf_id, object_id, mat | bytes: RtaMngSetMat, RtaMngUpdate_CalcRta; usa: RtaMngSetMat, RtaMngUpdate_CalcRta; pal: RtaMngSetMat, RtaMngUpdate_CalcRta; jpn: RtaMngSetMat, RtaMngUpdate_CalcRta; kor: RtaMngSetMat, RtaMngUpdate_CalcRta | breaks |
| SetMdlObjWMat | plain, no local, parameters in the order mdl_handle, buf_id, mat, object_id | bytes: RtaMngSetMat, RtaMngUpdate_CalcRta; usa: RtaMngSetMat, RtaMngUpdate_CalcRta; pal: RtaMngSetMat, RtaMngUpdate_CalcRta; jpn: RtaMngSetMat, RtaMngUpdate_CalcRta; kor: RtaMngSetMat, RtaMngUpdate_CalcRta | breaks |
| SetMdlObjWMat | plain, no local, parameters in the order mdl_handle, mat, object_id, buf_id | bytes: RtaMngSetMat, RtaMngUpdate_CalcRta; usa: RtaMngSetMat, RtaMngUpdate_CalcRta; pal: RtaMngSetMat, RtaMngUpdate_CalcRta; jpn: RtaMngSetMat, RtaMngUpdate_CalcRta; kor: RtaMngSetMat, RtaMngUpdate_CalcRta | breaks |
| SetMdlObjWMat | plain, no local, parameters in the order mdl_handle, mat, buf_id, object_id | bytes: RtaMngSetMat, RtaMngUpdate_CalcRta; usa: RtaMngSetMat, RtaMngUpdate_CalcRta; pal: RtaMngSetMat, RtaMngUpdate_CalcRta; jpn: RtaMngSetMat, RtaMngUpdate_CalcRta; kor: RtaMngSetMat, RtaMngUpdate_CalcRta | breaks |
| SetMdlObjWMat | plain, no local, parameters in the order object_id, mdl_handle, buf_id, mat | bytes: RtaMngSetMat, RtaMngUpdate_CalcRta; usa: RtaMngSetMat, RtaMngUpdate_CalcRta; pal: RtaMngSetMat, RtaMngUpdate_CalcRta; jpn: RtaMngSetMat, RtaMngUpdate_CalcRta; kor: RtaMngSetMat, RtaMngUpdate_CalcRta | breaks |
| SetMdlObjWMat | plain, no local, parameters in the order object_id, mdl_handle, mat, buf_id | bytes: RtaMngSetMat, RtaMngUpdate_CalcRta; usa: RtaMngSetMat, RtaMngUpdate_CalcRta; pal: RtaMngSetMat, RtaMngUpdate_CalcRta; jpn: RtaMngSetMat, RtaMngUpdate_CalcRta; kor: RtaMngSetMat, RtaMngUpdate_CalcRta | breaks |
| SetMdlObjWMat | plain, no local, parameters in the order object_id, buf_id, mdl_handle, mat | bytes: RtaMngSetMat, RtaMngUpdate_CalcRta; usa: RtaMngSetMat, RtaMngUpdate_CalcRta; pal: RtaMngSetMat, RtaMngUpdate_CalcRta; jpn: RtaMngSetMat, RtaMngUpdate_CalcRta; kor: RtaMngSetMat, RtaMngUpdate_CalcRta | breaks |
| SetMdlObjWMat | plain, no local, parameters in the order object_id, buf_id, mat, mdl_handle | bytes: RtaMngSetMat, RtaMngUpdate_CalcRta; usa: RtaMngSetMat, RtaMngUpdate_CalcRta; pal: RtaMngSetMat, RtaMngUpdate_CalcRta; jpn: RtaMngSetMat, RtaMngUpdate_CalcRta; kor: RtaMngSetMat, RtaMngUpdate_CalcRta | breaks |
| SetMdlObjWMat | plain, no local, parameters in the order object_id, mat, mdl_handle, buf_id | bytes: RtaMngSetMat, RtaMngUpdate_CalcRta; usa: RtaMngSetMat, RtaMngUpdate_CalcRta; pal: RtaMngSetMat, RtaMngUpdate_CalcRta; jpn: RtaMngSetMat, RtaMngUpdate_CalcRta; kor: RtaMngSetMat, RtaMngUpdate_CalcRta | breaks |
| SetMdlObjWMat | plain, no local, parameters in the order object_id, mat, buf_id, mdl_handle | bytes: RtaMngSetMat, RtaMngUpdate_CalcRta; usa: RtaMngSetMat, RtaMngUpdate_CalcRta; pal: RtaMngSetMat, RtaMngUpdate_CalcRta; jpn: RtaMngSetMat, RtaMngUpdate_CalcRta; kor: RtaMngSetMat, RtaMngUpdate_CalcRta | breaks |
| SetMdlObjWMat | plain, no local, parameters in the order buf_id, mdl_handle, object_id, mat | bytes: RtaMngSetMat, RtaMngUpdate_CalcRta; usa: RtaMngSetMat, RtaMngUpdate_CalcRta; pal: RtaMngSetMat, RtaMngUpdate_CalcRta; jpn: RtaMngSetMat, RtaMngUpdate_CalcRta; kor: RtaMngSetMat, RtaMngUpdate_CalcRta | breaks |
| SetMdlObjWMat | plain, no local, parameters in the order buf_id, mdl_handle, mat, object_id | bytes: RtaMngSetMat, RtaMngUpdate_CalcRta; usa: RtaMngSetMat, RtaMngUpdate_CalcRta; pal: RtaMngSetMat, RtaMngUpdate_CalcRta; jpn: RtaMngSetMat, RtaMngUpdate_CalcRta; kor: RtaMngSetMat, RtaMngUpdate_CalcRta | breaks |
| SetMdlObjWMat | plain, no local, parameters in the order buf_id, object_id, mdl_handle, mat | bytes: RtaMngSetMat, RtaMngUpdate_CalcRta; usa: RtaMngSetMat, RtaMngUpdate_CalcRta; pal: RtaMngSetMat, RtaMngUpdate_CalcRta; jpn: RtaMngSetMat, RtaMngUpdate_CalcRta; kor: RtaMngSetMat, RtaMngUpdate_CalcRta | breaks |
| SetMdlObjWMat | plain, no local, parameters in the order buf_id, object_id, mat, mdl_handle | bytes: RtaMngSetMat, RtaMngUpdate_CalcRta; usa: RtaMngSetMat, RtaMngUpdate_CalcRta; pal: RtaMngSetMat, RtaMngUpdate_CalcRta; jpn: RtaMngSetMat, RtaMngUpdate_CalcRta; kor: RtaMngSetMat, RtaMngUpdate_CalcRta | breaks |
| SetMdlObjWMat | plain, no local, parameters in the order buf_id, mat, mdl_handle, object_id | bytes: RtaMngSetMat, RtaMngUpdate_CalcRta; usa: RtaMngSetMat, RtaMngUpdate_CalcRta; pal: RtaMngSetMat, RtaMngUpdate_CalcRta; jpn: RtaMngSetMat, RtaMngUpdate_CalcRta; kor: RtaMngSetMat, RtaMngUpdate_CalcRta | breaks |
| SetMdlObjWMat | plain, no local, parameters in the order buf_id, mat, object_id, mdl_handle | bytes: RtaMngSetMat, RtaMngUpdate_CalcRta; usa: RtaMngSetMat, RtaMngUpdate_CalcRta; pal: RtaMngSetMat, RtaMngUpdate_CalcRta; jpn: RtaMngSetMat, RtaMngUpdate_CalcRta; kor: RtaMngSetMat, RtaMngUpdate_CalcRta | breaks |
| SetMdlObjWMat | plain, no local, parameters in the order mat, mdl_handle, object_id, buf_id | bytes: RtaMngSetMat, RtaMngUpdate_CalcRta; usa: RtaMngSetMat, RtaMngUpdate_CalcRta; pal: RtaMngSetMat, RtaMngUpdate_CalcRta; jpn: RtaMngSetMat, RtaMngUpdate_CalcRta; kor: RtaMngSetMat, RtaMngUpdate_CalcRta | breaks |
| SetMdlObjWMat | plain, no local, parameters in the order mat, mdl_handle, buf_id, object_id | bytes: RtaMngSetMat, RtaMngUpdate_CalcRta; usa: RtaMngSetMat, RtaMngUpdate_CalcRta; pal: RtaMngSetMat, RtaMngUpdate_CalcRta; jpn: RtaMngSetMat, RtaMngUpdate_CalcRta; kor: RtaMngSetMat, RtaMngUpdate_CalcRta | breaks |
| SetMdlObjWMat | plain, no local, parameters in the order mat, object_id, mdl_handle, buf_id | bytes: RtaMngSetMat, RtaMngUpdate_CalcRta; usa: RtaMngSetMat, RtaMngUpdate_CalcRta; pal: RtaMngSetMat, RtaMngUpdate_CalcRta; jpn: RtaMngSetMat, RtaMngUpdate_CalcRta; kor: RtaMngSetMat, RtaMngUpdate_CalcRta | breaks |
| SetMdlObjWMat | plain, no local, parameters in the order mat, object_id, buf_id, mdl_handle | bytes: RtaMngSetMat, RtaMngUpdate_CalcRta; usa: RtaMngSetMat, RtaMngUpdate_CalcRta; pal: RtaMngSetMat, RtaMngUpdate_CalcRta; jpn: RtaMngSetMat, RtaMngUpdate_CalcRta; kor: RtaMngSetMat, RtaMngUpdate_CalcRta | breaks |
| SetMdlObjWMat | plain, no local, parameters in the order mat, buf_id, mdl_handle, object_id | bytes: RtaMngSetMat, RtaMngUpdate_CalcRta; usa: RtaMngSetMat, RtaMngUpdate_CalcRta; pal: RtaMngSetMat, RtaMngUpdate_CalcRta; jpn: RtaMngSetMat, RtaMngUpdate_CalcRta; kor: RtaMngSetMat, RtaMngUpdate_CalcRta | breaks |
| SetMdlObjWMat | plain, no local, parameters in the order mat, buf_id, object_id, mdl_handle | bytes: RtaMngSetMat, RtaMngUpdate_CalcRta; usa: RtaMngSetMat, RtaMngUpdate_CalcRta; pal: RtaMngSetMat, RtaMngUpdate_CalcRta; jpn: RtaMngSetMat, RtaMngUpdate_CalcRta; kor: RtaMngSetMat, RtaMngUpdate_CalcRta | breaks |
| SetMdlObjWMat | plain, no local, the test on the cast | bytes: RtaMngSetMat, RtaMngUpdate_CalcRta; usa: RtaMngSetMat, RtaMngUpdate_CalcRta; pal: RtaMngSetMat, RtaMngUpdate_CalcRta; jpn: RtaMngSetMat, RtaMngUpdate_CalcRta; kor: RtaMngSetMat, RtaMngUpdate_CalcRta | breaks |
| SetMdlObjWMat | plain, no local, the `switch` inside the `if` | bytes: RtaMngSetMat, RtaMngUpdate_CalcRta; usa: RtaMngSetMat, RtaMngUpdate_CalcRta; pal: RtaMngSetMat, RtaMngUpdate_CalcRta; jpn: RtaMngSetMat, RtaMngUpdate_CalcRta; kor: RtaMngSetMat, RtaMngUpdate_CalcRta | breaks |
| SetMdlObjWMat | plain, no local, returns `int` | bytes: RtaMngSetMat, RtaMngUpdate_CalcRta; usa: RtaMngSetMat, RtaMngUpdate_CalcRta; pal: RtaMngSetMat, RtaMngUpdate_CalcRta; jpn: RtaMngSetMat, RtaMngUpdate_CalcRta; kor: RtaMngSetMat, RtaMngUpdate_CalcRta | breaks |
| SetMdlObjWMat | plain, no local, `int mdl_handle` | bytes: RtaMngSetMat, RtaMngUpdate_CalcRta; usa: RtaMngSetMat, RtaMngUpdate_CalcRta; pal: RtaMngSetMat, RtaMngUpdate_CalcRta; jpn: RtaMngSetMat, RtaMngUpdate_CalcRta; kor: RtaMngSetMat, RtaMngUpdate_CalcRta | breaks |
| SetMdlObjWMat | plain, no local, reads s_RtaMng itself | bytes: RtaMngSetMat, RtaMngUpdate_CalcRta; usa: RtaMngSetMat, RtaMngUpdate_CalcRta; pal: RtaMngSetMat, RtaMngUpdate_CalcRta; jpn: RtaMngSetMat, RtaMngUpdate_CalcRta; kor: RtaMngSetMat, RtaMngUpdate_CalcRta | breaks |
| SetMdlObjWMat | two nested plain helpers, the test in the outer one | bytes: RtaMngSetMat, RtaMngUpdate_CalcRta; usa: RtaMngSetMat, RtaMngUpdate_CalcRta; pal: RtaMngSetMat, RtaMngUpdate_CalcRta; jpn: RtaMngSetMat, RtaMngUpdate_CalcRta; kor: RtaMngSetMat, RtaMngUpdate_CalcRta | breaks |
| SetMdlObjWMat | plain, the pointer from a plain function that returns it | bytes: RtaMngSetMat, RtaMngUpdate_CalcRta; types the image lacks: [2]*struct:448, [32]struct:48, float[3], int[10] and 10 more; usa: RtaMngSetMat, RtaMngUpdate_CalcRta; pal: RtaMngSetMat, RtaMngUpdate_CalcRta; jpn: RtaMngSetMat, RtaMngUpdate_CalcRta; kor: RtaMngSetMat, RtaMngUpdate_CalcRta | breaks |
| SetMdlObjWMat | plain, parameter `struct _mdlmng *` | bytes: RtaMngSetMat, RtaMngUpdate_CalcRta; types the image lacks: [2]*struct:448, [32]struct:48, float[3], int[10] and 10 more; usa: RtaMngSetMat, RtaMngUpdate_CalcRta; pal: RtaMngSetMat, RtaMngUpdate_CalcRta; jpn: RtaMngSetMat, RtaMngUpdate_CalcRta; kor: RtaMngSetMat, RtaMngUpdate_CalcRta | breaks |
| SetMdlObjWMat | plain, parameter `void *`, cast at each use | bytes: RtaMngSetMat, RtaMngUpdate_CalcRta; usa: RtaMngSetMat, RtaMngUpdate_CalcRta; pal: RtaMngSetMat, RtaMngUpdate_CalcRta; jpn: RtaMngSetMat, RtaMngUpdate_CalcRta; kor: RtaMngSetMat, RtaMngUpdate_CalcRta | breaks |
| SetMdlObjWMat | plain, local `unsigned int`, cast at each use | bytes: RtaMngSetMat, RtaMngUpdate_CalcRta; usa: RtaMngSetMat, RtaMngUpdate_CalcRta; pal: RtaMngSetMat, RtaMngUpdate_CalcRta; jpn: RtaMngSetMat, RtaMngUpdate_CalcRta; kor: RtaMngSetMat, RtaMngUpdate_CalcRta | breaks |
| SetMdlObjWMat | plain, local `void *`, cast at each use | nothing differs | fits, refused: a crutch |
| SetMdlObjWMat | plain, local `sceVu0FMATRIX **`, the members by number | nothing differs | fits, refused: a crutch |
| SetMdlObjWMat | a macro with the local | bytes: RtaMngSetMat, RtaMngUpdate_CalcRta; types the image lacks: [2]*struct:448, [32]struct:48, float[3], int[10] and 10 more; locals: RtaMngSetMat has lpMdlMng, RtaMngUpdate_CalcRta has lpMdlMng; usa: RtaMngSetMat, RtaMngUpdate_CalcRta; pal: RtaMngSetMat, RtaMngUpdate_CalcRta; jpn: RtaMngSetMat, RtaMngUpdate_CalcRta; kor: RtaMngSetMat, RtaMngUpdate_CalcRta | breaks |
| SetMdlObjWMat | plain, #pragma sym off round it | nothing differs | equal, refused |
| SetMdlObjWMat | a friend in a C++ class, #pragma cplusplus on and off round it | nothing differs | equal, refused |
| GetWindVec | `static inline`, as landed | nothing differs | equal |
| GetWindVec | `inline` alone | nothing differs | equal |
| GetWindVec | plain `static` | types the image lacks: struct without a tag | breaks |
| GetWindVec | not static | types the image lacks: struct without a tag | breaks |
| GetWindVec | plain, a prototype first | types the image lacks: struct without a tag | breaks |
| GetWindVec | plain, behind its users | types the image lacks: struct without a tag | breaks |
| GetWindVec | plain, at the end of the file | types the image lacks: struct without a tag | breaks |
| GetWindVec | plain, the local `register` | types the image lacks: struct without a tag | breaks |
| GetWindVec | plain, the local in the block that uses it | types the image lacks: struct without a tag | breaks |
| GetWindVec | plain, no local, the function called twice | bytes: RtaMngUpdate_CalcRta; usa: RtaMngUpdate_CalcRta; pal: RtaMngUpdate_CalcRta; jpn: RtaMngUpdate_CalcRta; kor: RtaMngUpdate_CalcRta | breaks |
| GetWindVec | plain, local `float *` to the member | bytes: RtaMngUpdate_CalcRta; usa: RtaMngUpdate_CalcRta; pal: RtaMngUpdate_CalcRta; jpn: RtaMngUpdate_CalcRta; kor: RtaMngUpdate_CalcRta | breaks |
| GetWindVec | plain, local `void *`, cast at its use | nothing differs | fits, refused: a crutch |
| GetWindVec | plain, local `unsigned int`, cast at its use | nothing differs | fits, refused: a crutch |
| GetWindVec | a macro with the local | bytes: RtaMngUpdate_CalcRta; types the image lacks: struct without a tag; locals: RtaMngUpdate_CalcRta has lpBlast; usa: RtaMngUpdate_CalcRta; pal: RtaMngUpdate_CalcRta; jpn: RtaMngUpdate_CalcRta; kor: RtaMngUpdate_CalcRta | breaks |
| GetWindVec | plain, #pragma sym off round it | nothing differs | equal, refused |
| GetWindVec | a friend in a C++ class, #pragma cplusplus on and off round it | nothing differs | equal, refused |
<!-- /typed -->

## Minimality

The keyword removed from one function at a time.

<!-- minimal -->
33 rows, 0 untested: 33 needed

| Item | Test | Result | Verdict | Types in `.debug` |
| --- | --- | --- | --- | --- |
| Rta.c: RtaMemAlloc | keyword removed here alone | string: @STRING@RtaMemAlloc__FUi | needed | silent |
| Rta.c: SetMdlObjWMat | keyword removed here alone | nothing breaks | needed | not this form: it adds a type the image lacks in Rta.c |
| Rta.c: GetWindVec | keyword removed here alone | nothing breaks | needed | not this form: it adds a type the image lacks in Rta.c |
| Rta.c: RhrCheckHitParam | keyword removed here alone | bytes: RhrCheckHit | needed | not this form: it adds a type the image lacks in Rta.c |
| SfxCommon.h: SFX_MUL_MATRIX | keyword removed here alone | SfxMng.c: bytes: _SubFunc_Plume_Move, __SFXMNG_Ground_Act, __SFXMNG_Ground_Init, __SFXMNG_CallSfx_Act and 3 more; SfxCommon.c: bytes: SfxCalc_MakeMatrix_SPYRT, SfxCalc_MakeRotTransMatrix_I; SfxDraw.c: bytes: SfxDraw_DrawSprite_Wld2Pt, SfxDraw_DrawSprite_Wld2, SfxDraw_DrawSprite_Wld; SfxFlicker.c: bytes: _DrawFanCircle_3D_YAxis, _DrawFanCircle_3D; SfxDomanString.c: bytes: SfxDomanString_Draw; PtclMng.c: bytes: _Model2_SetMdlParamToMdlMng, __SFX_ActModel2, __SFX_InitModel2, __SFX_ActPlume and 15 more | needed | not this form: it adds a type the image lacks in SfxFileIO.c, SfxPLight.c, SfxScriptIF.c |
| SfxDraw.c: GetAlpha | keyword removed here alone | nothing breaks | needed | not this form: it adds a type the image lacks in SfxDraw.c |
| SfxFormat.c: erp_linear | keyword removed here alone | binding: erp_linear | needed | silent |
| SfxFormat.c: erp_none | keyword removed here alone | binding: erp_none | needed | silent |
| SfxFormat.c: erp_ei | keyword removed here alone | binding: erp_ei | needed | silent |
| SfxFormat.c: erp_eo | keyword removed here alone | binding: erp_eo | needed | silent |
| SfxFormat.c: erp_sei | keyword removed here alone | binding: erp_sei | needed | silent |
| SfxFormat.c: erp_seo | keyword removed here alone | binding: erp_seo | needed | silent |
| SfxFormat.c: __SFX_ZeroValue_char | keyword removed here alone | binding: __SFX_ZeroValue_char; order: function order | needed | silent |
| SfxFormat.c: __SFX_ZeroValue_u_char | keyword removed here alone | binding: __SFX_ZeroValue_u_char; order: function order | needed | silent |
| SfxFormat.c: __SFX_ZeroValue_short | keyword removed here alone | binding: __SFX_ZeroValue_short; order: function order | needed | silent |
| SfxFormat.c: __SFX_ZeroValue_u_short | keyword removed here alone | binding: __SFX_ZeroValue_u_short; order: function order | needed | silent |
| SfxFormat.c: __SFX_ZeroValue_int | keyword removed here alone | binding: __SFX_ZeroValue_int; order: function order | needed | silent |
| SfxFormat.c: __SFX_ZeroValue_u_int | keyword removed here alone | binding: __SFX_ZeroValue_u_int; order: function order | needed | silent |
| SfxFormat.c: __SFX_ZeroValue_float | keyword removed here alone | binding: __SFX_ZeroValue_float; order: function order | needed | silent |
| SfxFormat.c: __SFX_GetErpValue_char | keyword removed here alone | binding: __SFX_GetErpValue_char; order: function order | needed | silent |
| SfxFormat.c: __SFX_GetErpValue_u_char | keyword removed here alone | binding: __SFX_GetErpValue_u_char; order: function order | needed | silent |
| SfxFormat.c: __SFX_GetErpValue_short | keyword removed here alone | binding: __SFX_GetErpValue_short; order: function order | needed | silent |
| SfxFormat.c: __SFX_GetErpValue_u_short | keyword removed here alone | binding: __SFX_GetErpValue_u_short; order: function order | needed | silent |
| SfxFormat.c: __SFX_GetErpValue_int | keyword removed here alone | binding: __SFX_GetErpValue_int; order: function order | needed | silent |
| SfxFormat.c: __SFX_GetErpValue_u_int | keyword removed here alone | binding: __SFX_GetErpValue_u_int; order: function order | needed | silent |
| SfxFormat.c: __SFX_GetErpValue_float | keyword removed here alone | binding: __SFX_GetErpValue_float | needed | silent |
| SfxFormat.c: __SFX_GetValue_char | keyword removed here alone | binding: __SFX_GetValue_char; order: function order | needed | silent |
| SfxFormat.c: __SFX_GetValue_u_char | keyword removed here alone | binding: __SFX_GetValue_u_char; order: function order | needed | silent |
| SfxFormat.c: __SFX_GetValue_short | keyword removed here alone | binding: __SFX_GetValue_short; order: function order | needed | silent |
| SfxFormat.c: __SFX_GetValue_u_short | keyword removed here alone | binding: __SFX_GetValue_u_short; order: function order | needed | silent |
| SfxFormat.c: __SFX_GetValue_int | keyword removed here alone | binding: __SFX_GetValue_int; order: function order | needed | silent |
| SfxFormat.c: __SFX_GetValue_u_int | keyword removed here alone | binding: __SFX_GetValue_u_int; order: function order | needed | silent |
| SfxFormat.c: __SFX_GetValue_float | keyword removed here alone | binding: __SFX_GetValue_float | needed | silent |
<!-- /minimal -->
