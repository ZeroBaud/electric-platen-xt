# Electric-Platen-XT

A full-screen word processor in the style of Word 5.5, for DOS PCs that are too old for Electric Platen: an 8088, 8086 or 286, or any PC without VGA. It opens and
saves Word for DOS (`.DOC`) documents and plain text.

It was split off from [Electric Platen](https://github.com/ZeroBaud/electric-platen), which goes on for faster PCs. This version leaves out what an
8088 is too slow for: editing in page layout, drawn pages in Print Preview, and making an index or a table of contents.

**[User's manual](docs/manual.md)** · **[Example documents](demos)** · **[Changes](CHANGELOG.md)**

> So far it has run only in emulators, never on a real old PC. If you have one, please [tell us how it runs](https://github.com/ZeroBaud/electric-platen/discussions).

## What it does

Do you have old Word for DOS files? It opens, edits and saves Word 5.5 for DOS `.DOC` documents.

- **Opens and saves Word for DOS documents** up to Word 5.5, with their formatting, footnotes, bookmarks and style sheets.
  Plain text files too.
- **Looks and works like Word 5.5:** pull-down menus, a ribbon with fonts and sizes, a ruler, dialog boxes and the mouse.
- **Formats** letters, paragraphs, tabs, borders, columns, margins, headers and footers.
- **Style sheets:** use Word's own `.STY` files, or make your own.
- **Inserts** footnotes, annotations, bookmarks, page numbers, pictures and whole files, and marks words for an index and headings for a table of contents.
- **Finds and replaces** text, and undoes as many steps as you like.
- **Checks the spelling** in American English, suggests corrections and remembers your own words.
- **Handles long documents:** a book of 165 pages opens in little memory, as the document stays on the disk.
- **Shows the printed pages** as text in Print Preview, with columns, headers and frames in place, and **saves them as a PDF file.**
- **Prints plain text,** which almost any older printer takes: to a parallel or serial port on DOS, or to a file.

Still to come: printing with the printer's own fonts. Commands that aren't ready are grey in the menus.

## What you need

- **PC:** any from the 8088 on, with a CGA, EGA, VGA, MDA or Hercules card. With a 386 and VGA, take [Electric Platen](https://github.com/ZeroBaud/electric-platen) itself.
- **Memory:** 640 KB. In an emulator it still works with 392 KB, but an ordinary MS-DOS takes more for itself than the emulator does.
- **Disk:** a hard disk, or a floppy of 1.2 MB or more. On one of 720 KB there is room for `EP.EXE` without the folder `WORDS`;
  Spelling is grey then.
- A mouse is optional.

### How fast is it?

Seconds until the screen is finished, in a document of 24 pages. The 8088 is an IBM XT in the MartyPC emulator, which follows the real one closely, and Word 5.5
ran there with the same document and its usual settings. The 286 is the DOSBox-X emulator set to about that speed. A real PC will differ.

| | 8088, 4.77 MHz | Word 5.5 on the same 8088 | 286, about 8 MHz |
|---|---|---|---|
| Type a letter | 0.3 | 0.8 to 2 | 0.1 |
| Page Down | 0.9 | 2.0 | 0.2 |
| Page Up | 1.2 | 2.1 | 0.3 |
| Open a menu | 0.5 | not compared | 0.2 |
| Save | 10 | 16 | 1.7 |
| Check the spelling of the whole document | 124 | 350 | not measured |

The spelling check ran without stopping: the words each program didn't know were first put in its own list of added words. Word used the British dictionary of
Microsoft's free download. Looking for suggestions takes extra time, about 4 seconds for a word on the 8088, but you needn't wait for them.

### Graphics cards

It suits its looks to the graphics card. The same menu on three of them, on an XT in the MartyPC emulator:

| VGA | CGA | Hercules |
|---|---|---|
| ![The File menu on a VGA card, in color](docs/pictures/vga.png) | ![The File menu on a CGA card, in its 16 fixed colors](docs/pictures/cga.png) | ![The File menu on a Hercules card, in one color, with underlined shortcut letters](docs/pictures/hercules.png) |

The light blue in the VGA picture is a color bug in MartyPC 0.4.1: it should be light gray.

- **8088 and 8086:** if you type faster than it can draw, the letters wait and none is lost.
- **CGA:** no "snow" while the screen changes.
- **MDA and Hercules:** shortcut letters are bright and underlined, and what is chosen stands on a light bar.

**Keep a copy of documents that matter to you.** Saving also keeps the previous version, with the ending `.BAK`.

## Get it

Download the file that ends in `-dos.zip` from the [releases page](https://github.com/ZeroBaud/electric-platen-xt/releases). Unpack it into a folder
such as `C:\EPXT` and type `EP`. There is nothing to install. The manual and the example documents are included.

## Build it yourself

You need [Open Watcom](https://github.com/open-watcom/open-watcom-v2) 2.0 in `/opt/watcom`, on Linux with a C compiler and `make`:

```
make dos                # makes build/bin/dos/EP.EXE
```

`make` alone, with ncurses, builds the same program for a Linux terminal. It is there for the checks and for trying things out.

## First steps

Press **Alt** and a letter to open a menu, or **F10**. **Esc** goes back. The bottom line says what each command does.

| Keys | Do |
|---|---|
| Shift + arrows | Select text |
| Ctrl+B, Ctrl+U, Ctrl+T | Bold, underline, italic |
| Ctrl+X, Ctrl+C, Ctrl+V | Cut, copy, paste |
| Ctrl+Z, Ctrl+Y | Undo, redo |
| Ctrl+F, F3 | Search, find next |
| Ctrl+O, Ctrl+S, Ctrl+Q | Open, save, exit |

The [manual](docs/manual.md) has the rest, from a first letter on.

## Questions and bugs

Questions, ideas, or just to say how it runs on your PC: [Discussions](https://github.com/ZeroBaud/electric-platen/discussions) (shared with Electric Platen).
Bugs: [Issues](https://github.com/ZeroBaud/electric-platen-xt/issues).

## Credits

Written by ZeroBaud with the help of AI coding assistants: Claude (Anthropic)
and Codex (OpenAI).

The MS-DOS program is built with [Open Watcom](https://github.com/open-watcom/open-watcom-v2) and contains
parts of its run-time library, copyright Open Watcom Contributors and Sybase, Inc., under the Sybase Open Watcom Public
License 1.0. Their source code is available there under that license. `NOTICE` has the details and must go along with `EP.EXE`.

Published palettes (intermediate shades are our own):

- [Dracula](https://github.com/dracula/dracula-theme): MIT.
- [Nord](https://github.com/nordtheme/nord): MIT.
- [Catppuccin](https://github.com/catppuccin/palette): MIT.
- [Gruvbox](https://github.com/morhetz/gruvbox): MIT.
- [One Dark (Atom)](https://github.com/atom/one-dark-syntax): MIT.
- [Solarized](https://github.com/altercation/solarized): MIT.
- [Tokyo Night](https://github.com/folke/tokyonight.nvim): Apache-2.0.

The app-inspired schemes are our own designs.

## License

GNU General Public License version 3 or later ([COPYING](COPYING)), with one
added term: the "Original author: ZeroBaud" credit in the About box must be
kept ([NOTICE](NOTICE)).

Electric Platen is not made by or connected with Microsoft and contains no
Microsoft code. Some tests use Microsoft's Word 5.5 sample documents, which
are not included: see [tests/samples/word55/README.md](tests/samples/word55/README.md).

## Contributing

Bug reports and tests on real DOS PCs are welcome: see [CONTRIBUTING.md](CONTRIBUTING.md).
[docs/design.md](docs/design.md) explains how the program works, and why. [AGENTS.md](AGENTS.md) has the rules for AI coding assistants.
