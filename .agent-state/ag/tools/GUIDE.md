# Rewriting code of OpenMFC without looking at Microsoft's code

OpenMFC reimplements mfc140u.dll (x64). Some of its code was once written from a disassembly of Microsoft's DLL. That code has to go. It is deleted here; you write it again from the public headers, the public documentation and the behaviour you observe from outside. You never saw the old code, and that is why you do this.

## Rules (they are the reason for this task)
1. Allowed sources: the public MFC/ATL/Windows headers (`../../tc/msvc-dl`, only `include` folders), Microsoft Learn, the code in `src/`, and running programs against Microsoft's DLL. Not allowed: disassembling, dumping or decompiling any DLL, object file or library, Microsoft's MFC .cpp files or private headers, other copies of this repository or its git history (also on the web), and any folder outside this workspace apart from the public headers.
2. Do not write comments about addresses, "retail", registers, slots or offsets, and no numbers that only a disassembly could give. If you still find such comments or helpers in your files, do not use them: remove them and design it yourself. Say in the report what you saw.
3. Behave like Microsoft's DLL as far as a program can observe, also in odd cases, unless its DLL crashes, damages memory or returns garbage. Then do something safe. Message texts may differ.
4. Change only the files in `batch.txt` (and new `probes/`). A new header next to your files is possible if needed; report it. If another file needs a change, report it exactly; do not make it.
5. Do not commit or push. Do not touch other workspaces.

## Workspace
- `src/` the source, `base/` its state at the start (for `diff`). Missing bodies are `{ REWRITE; }`. Every `// Symbol: ...` line and the signature below it must stay.
- `./todo` missing bodies per file. `./build` compiles changed files and links `out/openmfc.dll` (missing bodies stop the program when called).
- `./run-probe NAME` compiles `probes/NAME.cpp` against the public MFC headers and runs it with Microsoft's DLL and ours; "same with both" is the goal. Give it `ref` or `our` for one of them. It runs up to 40 seconds without a user: no dialog may wait. End with `::TerminateProcess(::GetCurrentProcess(), 0)`, use `setvbuf(stdout, nullptr, _IONBF, 0)`.
- `./test CLIENT...` runs clients of the repository. `./check-cl` checks your files with Microsoft's compiler; it rejects some things clang accepts (functions declared in `namespace {}` and defined outside; lambdas that use a local `constexpr` without a capture).
- The machine has 4 cores for 4 agents. No `make -j`, no long loops. Stop only processes you started.

## Steps
1. Read your files, the public header, and who calls the functions. Read the documentation.
2. Observe first: write probes that derive from the public class, log every overridable call, message, rectangle, member, and print results for normal, odd and wrong arguments. For exported functions without a public declaration, declare them yourself with the mangled name via GetProcAddress.
3. Write simple, idiomatic C++ in the style of the rest: real members and classes, small helpers, few comments (why, not what). `extern "C" impl__...` bodies should mostly forward to it.
   Call functions a program can override through the object: `obj->Fn()` or `openmfc::detail::Virtual<slot>(impl__X)(obj, ...)` (`detail/VirtualCall.h`). Constructors that are exported install their table with `detail::tables::InstallOnReturn` and return the object. A class returned by value is built with placement new in raw memory.
4. Compare: `./run-probe` until only explained differences remain. Random input finds more than hand-made cases.
5. Write `probes/keep_<name>.cpp`: a readable CHECK test for the repository that passes with both DLLs. It also runs on real Windows with both DLLs, so it must not depend on Wine: no exact fonts or text widths, no system colours by value, no theme pixels, no corner pixels of shapes, no hidden or shown file extensions, no display scaling, no write access to HKEY_LOCAL_MACHINE or assumption about it (tests on Windows run as administrator), short waits, initialize COM if the code uses it (AfxOleInit), no order of messages that Windows may change. Avoid Windows macro names such as `small`. It prints one line at the end and ends with TerminateProcess.
6. Run `./check-cl` and the clients.

## Drawing code: compare the calls, not only the pixels
Wine draws some shapes alike that Windows does not (RoundRect with a 2x2 ellipse against Rectangle). For drawing functions also record an enhanced metafile with both DLLs and compare the records. `shapes_example.cpp` in this folder shows how.

## Module state and exceptions
Functions that call back into the program switch the module state in some cases only, and delete a caught exception before or after switching back. Observe it: create the object under another AFX_MODULE_STATE, print AfxGetModuleState() in the handler and in the destructor of a thrown exception.

## Windows that are destroyed inside their own notifications
Destroying a list, edit or combo box while it sends its own notification (loss of focus) crashes on real Windows although Wine survives it. Destroy it after the message has returned.

## Report
Finish with a short report: what is done, bugs of the old behaviour that you found, differences that remain and why, changes needed outside your files, what you wrote without being able to observe it, and any accidental exposure to old code or disassembly. State only what you ran.

- Stop only processes you started yourself, by process id. Never pkill/killall by name: other agents run the same tools.

- Real Windows calls window procedures again inside SetWindowPos, SetParent, ShowWindow, DestroyWindow and SendMessage (e.g. WM_NCCALCSIZE) in more cases than Wine. Never hold a lock, an iterator or a reference into a container across such calls or across virtual calls; a std::mutex locked twice ends the program.

- Wine swallows access violations inside window procedures; real Windows ends the program. A keep test must run without any line "CRASH" with both DLLs. Destroy windows explicitly before their C++ objects die.

- Keep tests must not read members that Microsoft leaves uninitialised, and must compile with Microsoft's own compiler (a lambda must capture everything it uses).
- A document or window that MFC deletes itself (CDocument with its last view: m_bAutoDelete = FALSE; frames, views, popup menus: PostNcDestroy) must not be on the stack of a test: Windows ends with heap corruption, Wine shows nothing.
- No file names that Windows reserves (con, prn, aux, nul, com1, lpt1 with any extension).
