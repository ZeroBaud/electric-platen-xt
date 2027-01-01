# Electric-Platen-XT design

How Electric-Platen-XT works inside, the choices behind it, and what is planned. It was split off from
[Electric Platen](https://github.com/ZeroBaud/electric-platen) after version 0.6.4, on 2026-12-29, and needn't stay in sync with it.
To build it, see the [README](../README.md); to use it, the [manual](manual.md).

- [Aims](#aims)
- [Platforms](#platforms)
- [The C version](#the-c-version)
- [Screen](#screen)
- [Documents and files](#documents-and-files)
- [Spelling](#spelling)
- [Printing](#printing)
- [Differences](#differences) from Word 5.5 and the C++ version
- [Speed and memory](#speed-and-memory)
- [Checks](#checks)
- [Roadmap](#roadmap)

## Aims

- A word processor that feels like those of the 1980s, Word 5.5 for DOS in particular: menus, the keyboard first, and a
  screen that knows about pages.
- It reads and writes Word for DOS documents without losing anything. What it can't keep, it says.
- Writing, editing, saving and printing fit a DOS PC with an 8088 and 384 KB of memory, about as fast there as in Word 5.5.
  What causes a substantial delay there is [left out](#what-was-left-out).
- It will print properly on whatever printer it is given, as word processors of that time had to: daisywheels, dot-matrix
  printers and lasers.

Only the style of Word 5.5 is copied: no Microsoft code, names, text or artwork.

Not aims: Word for Windows `.doc` files, and a graphical interface that needs a mouse.

## Platforms

| System | How |
|---|---|
| MS-DOS | An 8088 or newer, 384 KB of memory. A 16-bit program without a memory extender, built with Open Watcom |
| Linux | Only for the checks and for trying things out. A terminal of at least 80 columns by 25 rows, through ncurses |

- Only the files `screen_*.c`, `folder_*.c` and `port_*.c`, and `dos16.c`, are made for one system. `scan.h` and
  `small_math.h` have assembly language for DOS and the same in C for the others.
- The smallest screen is 80 by 25, the standard DOS screen. Phones are not a target.
- The DOS program has run only in the DOSBox-X and MartyPC emulators so far, not on a real PC.

## The C version

Up to 0.5.0 Electric Platen was a C++ program that took about 2.8 MB with a short document open. It was then converted to C, to
look and behave the same in far less memory. The C++ version is in Git under the tag `v0.5.0`.

Word 5.5 managed with 640 KB because it never loaded the document. This version works the same way.

### Memory

- Everything has to fit in 384 KB: DOS, the program, the screen, the document and undo. More memory only adds speed or convenience, as set out below.
- All memory is asked for through `memory.h`, so that it can be counted.
- There is no floating point, because many PCs of the time had no maths chip.

Some features keep much in memory, such as pages worked out ahead. For them:

1. **If memory runs out, the feature stops cleanly.**
2. **Go slower or smaller before refusing.** Refuse only what can't work.
3. **Never limit opening, editing or saving.** A document is as safe on a PC with 384 KB as on any other.
4. **Always say why** something isn't possible, such as "Not enough memory to open another document".
5. **Memory beyond 640 KB is an optional speed-up, never a requirement.** Without it everything works the same. This isn't built yet. The plan: the program finds it by itself, asks the
   PC's own driver for it (upper memory, XMS or EMS), and keeps there what it would otherwise read from the disk again. There will be no DOS extender.

These rules don't help with code that always stays in memory, or with the 64 KB for fixed data: both are the same on every PC. So a command's code is loaded only when it is needed.

### What was left out

What causes a substantial delay on an XT isn't in this version. Timed on an emulated XT on 2026-12-29:

| Left out | Why |
|---|---|
| Layout view, and lines on the screen that break as printed | Every change lays out whole pages |
| Drawn pages in Print Preview | They need a 386 and a VGA; the pages show as text |
| Making an index or a table of contents | 2 minutes for 24 pages, 16 to 20 for 158. Marking entries stays |

- Save as PDF takes about 23 seconds a page and stays, with a warning that says how long it will take (a 286 needs 3 seconds a page, and warns if that
  makes a minute or more). `screen_find_speed()` finds out for that how fast the PC is. Nothing else depends on it: every PC has the same features.
- Word Count (3 minutes for 158 pages) and long searches (half a minute) stay. Opening, saving and printing stay, however long they take.
- **The document keeps everything.** Columns, frames, footnotes, finished lists and all else are kept, saved and printed.
- **Long work through the pages of a document shows a box (`progress.c`):** the page, a bar, the time left going by the pages already done, and a mark that
  turns each second, so that nobody takes a slow PC for a hung one. It appears after a second, and Esc stops the work within a line or so. Save as PDF and
  printing use it.

### The document stays on disk

- A document (`document.c`) is a list of pieces. Each is a stretch of the opened file, or of a scratch file that takes everything
  new. An edit changes the list, never the text. So the length of a document or a paragraph hardly matters.
- A place in the text is a count of bytes from its start. Paragraphs aren't numbered.
- `store.c` reads files in pages of 512 bytes and keeps the last used ones in memory: 16 KB on DOS. The scratch file is only made
  when they no longer hold what is new.
- Room on the disk is taken before it is needed. An edit that doesn't fit is refused and changes nothing. If a disk can't be
  read, the program asks for it.
- Formats (`formats.c`) are Word's own bytes, each different one kept once.
- Footnotes, bookmarks and section ends are links to places in the text, and move with it.

A file can have about 8 MB, which is Word's own limit, and 65,535 different formats.

### Editing and undo

- All changes go through `edit.c`. Undo is a chain of records in the scratch file: what was where before. Its only limit is the disk.
- Every command is one undo step, also Replace All, or a box that changes many paragraphs.
- Cut, copy and paste bring footnotes along, and bookmarks if both their ends were cut and the document hasn't got them any more.
- A format change touches single properties inside Word's bytes and leaves the others as they are, also those the program doesn't know.

### Lines and pages

- **Footnotes** stand at the foot of the column that has their number, under a line two inches wide, in Print Preview and on paper. The row with a number and the
  first row of its note stay together. A long note goes on in the next column or sheet, before that one's own notes, under a line as wide as the
  column. With notes at the end of the section they flow after its last line. No list of notes is kept: `sheets.c` walks the links, and where a note goes on
  is part of where a sheet starts. Draft shows the notes at the end of the text, so its page numbers can differ.
  A number in a frame, header or footer puts its note in the column where the text flows at that point.
- Lines (`lines.c`) are worked out when they are needed and not kept, except those on the screen. In a very long paragraph they are
  counted from a place shortly before, so they may break a little differently after a jump.
- A line's page depends on all lines before it. `pages.c` keeps the count at no more than 512 points (4 KB), which lie further apart
  the longer the document is.
- Pages are counted while no key is pressed. After an edit the count goes on from there, and ends where it agrees with
  an old point. Far beyond the count, the page shows as ? until the count gets there.
- `sheets.c` lays out the sheets of paper for Print Preview, PDF and printing. Only the last few are kept, and of all others where they start.
- While no key comes, `sheets_work_ahead()` works out the printed pages too, so that Print Preview opens at once, also at the last page.
  Only where they start is kept, in the scratch file (`KeptSheets`). Edits are noted and followed together later. A key ends it at any
  time, and with little memory it isn't done at all.
- The window draws only the rows that changed.

### Parts loaded from disk

On DOS most commands are in `EP.EXE` but not in memory. Open Watcom's own loader reads a group of them when it is needed, into a place that
the groups share. The `Makefile` lists the groups: `LOADED_n` for the first place, `BESIDE_n` for a second one, for parts that work
together with some of the first.

- A private function whose address is given away may only be called while its group is loaded. So what calls it, such as `box.c` or
  `dialog.c`, always stays in memory.
- Two groups in the same place that call each other back and forth are very slow.

### Where things are

| Files in `src/` | What they do |
|---|---|
| `store` `formats` `document` `edit` | The document and its changes |
| `properties` `paragraph_extras` `sections` | Word's format bytes: letters, paragraphs, sections |
| `word_open` `word_save` `text_open` `codepage` | Reading and writing files |
| `style_*` `styles` | Style sheets |
| `lines` `pages` `sheets` `scan` | Lines and pages |
| `window` `page_paint` `bars` `ruler_tabs` `window_mouse` | The main window |
| `menu` `dialog` `box` `drop_list` `file_box` `form_fields` `mouse` | What menus and boxes share |
| `*_boxes` `*_commands` `format_box` `list_boxes` `preferences` | The commands and their boxes |
| `insert` `entries` `search` | What Insert and Search do |
| `settings` `view_*` `color*` | Choices kept in `ep.ini`, and colors |
| `printer` `paper_lines` `print_pages` `print_strokes` `page_list` | The pages as they print |
| `hidden_text` `hidden_view` `screen_lines` | The screen without hidden text; `screen_lines` is a second copy of `paper_lines`, so that DOS can load it apart from the pages for paper |
| `go_to` `go_to_pages` `word_count` | Go To and Word Count |
| `preview` `text_preview` `picture_*` `pdf_*` | Print Preview and PDF |
| `print_command` `text_pages` `output_file` | The Print box and plain text for a printer |
| `port_dos` `port_none` `serial_box` | Printer ports |
| `screen_*` `folder_*` `files` `dos16` `pc_speed` | Talking to the system |

Each file begins with a comment that says more.

## Screen

- **The look** is Word 5.5's: menu bar, ribbon, ruler, the document in a window with scroll bars, a status bar and a line of help.
  All but the document can be hidden. Commands that aren't built yet are grey in the menus.
- **Menus and boxes cover the window, which isn't drawn anew for them.** Before a key that may open one, `window.c` keeps a picture of the
  screen (`screen_keep()`, 4 KB). Afterwards `window_uncover()` puts it back, but only if all in `WindowState` is as it was: text, cursor,
  selection, style sheet, colors and view. Whatever else comes to decide the window's looks must be added there. Without memory for the
  picture, or after a change, everything is drawn as usual. What a menu asks before it opens must not need a part that is loaded from the disk.
- **Everything can be done with the keyboard.** The mouse is an addition, and can be switched off to leave it to the terminal.
- **One view.** Draft shows one long column at the section's width. Columns, frames, headers and footers show in their places in Print Preview.
- **Cells.** A letter takes one cell, a tenth of an inch wide and a sixth high. A larger letter doesn't show larger there, but
  the ribbon says its size.
- **The page stands in the middle.** The section that the cursor is in is centered.
- **Formatting** shows as colors and as bold, underline and italic where the screen has them. The file is never changed to suit the screen.
- **Colors.** There are 23 schemes, and every part of the screen can be changed. A VGA loads the sixteen exact colors of
  the scheme; a terminal shows the nearest of its 256. Colors on DOS go through the BIOS, because not every screen notices those written to the card
  directly. The box warns of pairs that are hard to read.
- **Choices** are kept in `ep.ini`, plain text that can be repaired by hand. Lines the program doesn't know stay as they are. The file is written
  once for a change, however many settings that touches, because it may be on a floppy disk.

## Documents and files

### Word for DOS

Word 1.0 to 5.5 share one layout with Microsoft Write: a header, the text, then pages of 128 bytes with the formatting. The
sources for it, and where real files differ from them, are in [reference/word-doc-format](reference/word-doc-format/README.md).
What is known about each part of the file is in [COVERAGE.md](reference/word-doc-format/COVERAGE.md).

- A save is written from the document, never copied from the opened file.
- If a file holds something the program can't write back, or its tables are damaged, it opens with a list of what is wrong. It can then be saved
  as plain text only, so nothing is lost without a word.
- Saving writes a temporary file beside the document, which then takes its place. The old file stays as `.BAK`.
- Word's own caches, such as the page table, are left out. Word makes them anew.

### Plain text

- A file opens by what it holds, not by its name. A new file is a Word document if its name ends in `.DOC` or it has none yet, else plain text.
- Text is read as UTF-8, or as a DOS code page if it isn't valid UTF-8. It is saved with the letters and line ends it had.
- A document has one byte for each letter, in code page 437 or 850. Text with letters that neither has shows them as ? and can't be saved.

### Style sheets

- Word's own `.STY` files are read and written. A document stores only the sheet's name.
- The sheet is looked for by that name from the document's folder, then beside the document, then in the present folder. If it is missing, the
  document shows without styles, and a message says so.
- `NORMAL.STY` is looked for beside the document, then beside `ep.ini`; else a built-in one of our own is used. A Word
  document that names `NORMAL.STY` can therefore look different here.
- Text keeps its reference to a style. Changing such a paragraph directly writes out all its properties and keeps the style's number, as Word does. That needs the sheet.
- Changes to styles are undo steps, but reach the `.STY` file only when it is saved. Save never changes `NORMAL.STY`; only Save As does, after a warning.
- Two keys may not begin alike if one is a single letter, such as `N` and `NO`: Word 5.5 mixes up the styles of such a sheet.

### Headers, frames and lists

- A header or footer is a paragraph in the text, marked with the pages it belongs to. Draft shows it where it stands, Print Preview on each page.
- A positioned paragraph is a frame that text runs around. Neighbours with the same position share one frame.
- Index and table of contents use Word's own hidden marks (`.i.` and `.c.`) and boundaries, so Word or
  Electric Platen can make the lists. This version only makes the marks.
- A picture is Word's link to a file, not a copy. The screen shows a box with its name; a PDF shows the picture if
  it is PCX or one of Word's screen captures (`.SCR`).

## Spelling

Utilities > Spelling and F7 check from the cursor's word through the main text and notes, or just a selection. The code came from Electric Platen 0.9.0.
The American English list is `words/american.lex` beside the program; its packed file format is in `src/words.h`.
`tools/make_words.c` builds it from the two source lists. Own words are UTF-8 lines appended to `ep-words.txt` beside `ep.ini`.

The document and list are read in small pieces. The keys take about 5 KB, and a 4 KB cache remembers known words. Everything is freed when the command ends.
Nothing is kept for each paragraph or for the whole document. Each replacement is its own undo step and keeps the first letter's look.
With little memory, as on a PC with 384 KB, the document lends 40 of its pages meanwhile (`store_lend()`), but keeps at least eight.
The command, walker, list reader and suggestions share one DOS loaded group.

The box appears before the suggestions are found, and a waiting key ends the search for them without being lost.
There are no marks under words while writing: typing never has to read the list.

## Printing

EP can send plain text to a parallel port on DOS, and write it to a file everywhere. Print Preview and Save as PDF use the same pages.

### The engine

`print_pages.c` puts the document on pages: letters, lines, shading and pictures, each with its place in twips (1,440 to an inch).
It knows nothing of screens or printers. Whatever shows or writes the page only takes these parts.

- Hidden text is left out, and lines break by the printer's letter widths. So the count of pages can differ from that on the screen.
- Lines are a sixth of an inch high. Automatic spacing adds whole lines above taller letters. Other spacings are kept, so large letters can
  touch the line above.
- Small capitals are four fifths of the size. That is our own choice.

### Print Preview

- It shows the pages as text, with every line where it will fall.
- Pages are counted in the background, with the number so far in the top row. End waits for the count and shows it in a box.
- Typing must keep up on an XT. On DOS a typed letter is put on the screen at once, and lines, pages and bars follow when no key comes for
  0.4 seconds, the line is full or another kind of key is pressed; all letters since then count as one insertion (`follow_letters()`).
  Where a letter can't be shown at once (centered lines), up to 14 are taken together while keys wait. A timer routine keeps
  64 more keys than the BIOS's 15, so that none is lost during a long redraw.
- One-color cards (MDA, Hercules) have a table of their own in `colors.c`: menus and boxes light on dark, shortcut letters bright and
  underlined, the chosen item and the bars dark on light, bold and underlined text really so, no shadows. Color schemes change nothing there.
- An IBM CGA shows "snow" when its memory is used while it draws. On such cards `screen_dos.c` draws in a copy of
  the screen in ordinary memory (4 KB), and copies the changed parts to the card in the pause between two pictures. It never reads the card.

### Save as PDF

PDF is treated as one more printer, with the fonts every PDF reader has built in.
DOS and Linux write the same file.

### Plain text for a printer

File > Print writes the pages as the simplest printers take them (`text_pages.c`), to a file or a [port](#printer-ports-on-dos): ten letters to an inch, six lines to an inch, CR and LF after each
line and a form feed after each page. Text on the paper's very last line ends with CR only, or the form feed would push out an empty sheet.

- The pages are laid out with the built-in TTY, whichever printer is chosen, because the lines must fit letters that are all as wide. So lines and pages can
  differ from those on the screen. "This page" is the page that shows the cursor's place.
- A page is put together in memory first (6 KB for Letter), as its columns, frames and headers don't come in the order of its lines.
- Letters are plain ASCII, with stand-ins such as `e` for `é`, or those of the IBM PC (code page 437). The bottom line says how many letters have a stand-in.
- Bold and underline are left out, or made with backspaces: bold is struck twice, and `_` is struck over the letter. Italic is underlined then.
- Fonts, shading and pictures are left out.
- Like a PDF, the file gets its name only when it is complete (`output_file.c`).
- An emulated XT takes about 12 seconds a page, half as long as for a PDF.

### Printer descriptions

Each printer is a text file, so that adding one doesn't change the program. So far a description holds only fonts and letter widths:
[printers/README.md](../printers/README.md) explains the format. There are two, for PDF and for a plain teletype (TTY).
Reading one as text takes an XT many seconds, so `make dos` also puts a ready-made copy (`.epw`, by `tools/ready_printer.c`) beside each. EP uses it only while
its sums fit the `.epf`; without it, or after someone changes the text, it reads the text.
TTY is built in too, so `EP.EXE` works alone.

A document stores Word's font numbers. The description says which font each number is, and which one stands in for those the printer hasn't got.
Choosing another printer never changes the document.

For printing on paper a description will also need:

- codes to start and end a job, to choose fonts, and for bold, underline and the other looks
- combinations that don't work on that printer
- how each letter prints, including substitutes, and letters made of two with a backspace
- line spacing, fine movement, and the size and margins of the paper

Every code cites its manual and page, and is marked documented, emulated or tested on paper. Codes are never written from memory.

### Planned for paper

- What a printer lacks gets a stand-in: bold is struck twice, underline becomes a backspace and `_`, italic becomes underline.
- Every job ends with a form feed and is titled `Electric Platen`, so that other programs sharing a printer can recognise it.
- Jobs go to a [printer port](#printer-ports-on-dos).

| Family | Examples |
|---|---|
| Plain teletype | Any printer, any text queue |
| Teletype with backspace | Daisywheels, most dot-matrix printers |
| Epson FX (9-pin) | Epson FX/RX/MX, Okidata in FX mode, Star, Panasonic |
| Epson LQ (24-pin) | Epson LQ series and compatibles |
| IBM Graphics / Proprinter | IBM printers and compatibles |
| Tandy DP | Tandy DMP series |
| Okidata Microline | Oki printers in their own mode |
| Daisywheel (Diablo 630) | Diablo, Qume, NEC Spinwriter |
| HP PCL | LaserJet and compatibles |
| PostScript | PostScript lasers |

The first will be those that can be checked on real paper: both teletypes and Tandy DP. The others are written from manuals and marked as not
tested until someone prints with them. The [roadmap](#roadmap) has the order.

### Printer ports on DOS

Steps 1 to 3 below are built; the printers' own codes aren't. This is the usual way to get pages out: the printer draws its own letters, so there is far less to work out
than for a PDF. Save as PDF stays there as an option, and says first how long it will take.

**In the Print box**

- Where to: LPT1 to LPT3, COM1 to COM4, or a file. Only ports that the PC has are offered. Then all pages, this page or from one to another, and the
  number of copies.
- For a COM port also its speed, data bits, parity, stop bits, and how the printer says "wait": by its cable (hardware) or by XON/XOFF. All must be the
  same as on the printer, whose manual or switches tell.
- `ep.ini` remembers the port (`print_to`), the letters and how bold and underline are made, but not the pages and copies.
- Printer Setup stays where the kind of printer is chosen; the port is a separate choice.

**How the bytes get there**

- The print engine and the printer's description make the bytes. `port_dos.c` only sends them, so everything before it can be checked with files.
- Parallel (`port_dos.c`): through the BIOS (INT 17h; the file names its sources), which also tells whether the printer is on, has paper and is ready. That works on every PC, and with programs that send a
  port elsewhere.
- Serial (`port_dos.c` too): by the chip itself, as the BIOS can't hear a printer say "wait" while it sends. EP uses no interrupts. It looks before
  each byte, and if several came from the printer meanwhile, the chip keeps the newest, which is the one that counts; a 16550's buffer is off for that.
- By cable, both DSR and CTS must be on. If a port's interrupts are on, another program such as a mouse driver listens to it: EP asks first, and
  puts everything back afterwards. An XOFF is remembered beyond the job, because the printer may still be full.
- The settings (`serial_box.c`) are asked for at a port's first print, and kept in `ep.ini` for each port (`com1` to `com4`).
- The page is worked out in pieces and sent as it goes. Nothing needs a copy of the job on the disk, which can be a nearly full floppy.

**When something goes wrong**

- EP looks at the printer before the first byte. If it is off, out of paper or not ready, a box says which, with Try Again and Cancel. Nothing was sent
  yet, so trying again is safe.
- If it stops in the middle, EP waits, says so in the progress box, and goes on from the same byte when the printer is ready. EP never
  sends anything twice by itself: part of it may be on paper already.
- A serial printer that says nothing can't be told from one that is switched off. The box then says only what EP knows.
- The box from `progress.c` shows the page and the time left. Esc stops the job. The printer still prints what it holds, so EP says that the page may
  be incomplete, and offers to push out the paper with a form feed.
- "Sent to LPT1" is all that EP claims at the end, not "Printed".

**In this order**

1. The Print box and plain text to a file, on all systems. Built.
2. The parallel port, with plain text and with backspace for bold and underline. Built; tried in an emulator, not on paper.
3. The serial port, by cable or XON/XOFF. Built; tried in an emulator with a made-up slow printer, not on a real PC or on paper.
4. The printer's own codes, beginning with the Tandy DMP-133.

**How it is tested:** the bytes with files on every system, the ports in DOSBox-X, which can write what arrives there to a file, and an XT's speed there too.
The maintainer runs all prints on real printers. The BIOS calls and the serial chip's registers are looked up in a cited reference when they are built.

**The starting printer** is TTY, so that lines and pages match what a port printer puts on paper. A printer that was chosen before stays.

**Left out:** printing in the background while someone types. On an XT it would slow the typing.

## Differences

The program began as a close copy of the way Word 5.5 looks and works. It keeps that look, but new parts do what makes sense to today's
users. These differences are meant.

**Better than both, or new**

- Where the frames of two rows of a table touch, their lines are joined. The file stays the same.
- Save as PDF.
- Undo has no limit but the disk.

**Unlike Word 5.5**

- The look follows Word, but the keys are today's: Ctrl+S, Ctrl+C, Ctrl+Z and so on. Ctrl+T is italic, because a terminal can't tell Ctrl+I from Tab.
- A new page number is centered; Word puts it 7.25 inches from the left.
- A new header or footer is for all pages; Word leaves out the first.
- Index and contents marks are made in boxes; in Word they are typed and hidden by hand.
- A mixed check box goes from `[-]` to On, Off and back to `[-]`; in Word every check box has `[-]`.

**Unlike Electric Platen:** see [What was left out](#what-was-left-out).

**Unlike the C++ version**

- Page Down and Page Up move the whole page and keep two rows, as in Word.
- Going far ahead shows the place at once; the C++ version counted all pages first.
- Print Preview opens before all pages are counted.
- Plain text keeps its letters and line ends; the C++ version always wrote UTF-8 with LF.
- Boxes show `[-]` or an empty field for what is mixed in a selection; the C++ version showed the first letter's setting.
- A layout for the very last paragraph adds an empty paragraph after it, as in Word, because the file can't hold it otherwise.
- A section whose looks come from a style can be changed directly.
- A new document has Word's margins of 1.25 inches from the start; the C++ version showed 1 inch until it was saved and opened again.
- An index gives the right page beside a frame at a page's end, where the C++ version's could name the next.
- The start-up screen is a simple box with a typewriter.

## Speed and memory

A slow 386 must keep up with typing. No new feature may make typing or scrolling slower. "Fast enough" means as fast as Word 5.5, timed in the same way.

Measured before the split from Electric Platen, in DOSBox-X as a slow 386 with 384 KB (3,000 cycles):

| What | Electric Platen | Word 5.5 |
|---|---|---|
| A letter, title page of `SHOPBOOK.DOC` (165 pages), Draft | 60 ms | 50 ms |
| A letter in `HANDBOOK.DOC` | 20 ms | 20 ms |
| Enter | 80 ms | 30 ms |
| The slowest Page Up, from the end of `SHOPBOOK.DOC` | 550 ms | 210 ms |
| Searching all of `SHOPBOOK.DOC` | 3 s | 4 to 5 s |

The documents named here are in `tests/samples/old-demos`.

Memory left free: 52 KB with `REPORT.DOC` open, 44 KB with `SHOPBOOK.DOC`.

## Checks

- `make check` makes random edits and undoes them, also on a full disk, presses random keys on a made-up screen, and opens damaged files.
  Pages and sheets counted after an edit are compared with those made from nothing.
- `tests/saved.txt` has a sum for each saved sample. A changed sum means that saving changed. The first ones were made
  from files that had been checked in Word 5.5 itself.
- `tests/looks.txt` does the same for how documents look: where lines start, what stands where on each page. It also covers the color schemes. The first sums were made when the last comparison with the C++ version had passed.
- Some checks need Microsoft's sample documents, which
  [aren't in the repository](../tests/samples/word55/README.md).
- `make measure` builds a DOS program that measures memory and time.
- GitHub runs `make check` on Linux for every pull request and every push to `main`
  ([how](../CONTRIBUTING.md#the-automatic-check)).

## Roadmap

1. Measure size, memory and speed anew, now that the parts above are gone.
2. Plan how to make it faster on an 8088, with more assembly language where it helps.
3. The printers' own codes, beginning with the Tandy DMP-133.
4. Try it on a real PC.

Larger new features, such as several open documents, are for Electric Platen, not for this version.
