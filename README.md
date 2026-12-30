# Electric-Platen-XT

A full-screen word processor in the style of Word 5.5, for the oldest DOS PCs: an 8088 or 8086 with 384 KB of memory. It opens and
saves Word for DOS (`.DOC`) documents and plain text.

It was split off from [Electric Platen](https://github.com/ZeroBaud/electric-platen), which goes on for faster PCs. This version leaves out what an
8088 is too slow for: editing in page layout, drawn pages in Print Preview, and making an index or a table of contents.

**[User's manual](docs/manual.md)** · **[Example documents](demos)** · **[Changes](CHANGELOG.md)**

> Version 0.1.1, split off from Electric Platen after its version 0.6.4. Tested only in emulators so far, never on a real PC.
> 640 KB of memory is recommended: with 384 KB and an ordinary MS-DOS there may not be enough left. That is not tested.

## What it does

Do you have old Word for DOS files? It opens, edits and saves Word 5.5 for DOS `.DOC` documents.

- **Opens and saves Word for DOS documents** up to Word 5.5, with their formatting, footnotes, bookmarks and style sheets.
  Plain text files too.
- **Looks and works like Word 5.5:** pull-down menus, a ribbon with fonts and sizes, a ruler, dialog boxes and the mouse.
- **Formats** letters, paragraphs, tabs, borders, columns, margins, headers and footers.
- **Style sheets:** use Word's own `.STY` files, or make your own.
- **Inserts** footnotes, annotations, bookmarks, page numbers, pictures and whole files, and marks words for an index and headings for a table of contents.
- **Finds and replaces** text, and undoes as many steps as you like.
- **Handles long documents:** a book of 165 pages is no trouble on a PC with 384 KB of memory.
- **Shows the printed pages** as text in Print Preview, with columns, headers and frames in place, and **saves them as a PDF file.**
- **Prints plain text,** which almost any older printer takes: to a parallel or serial port on DOS, or to a file.

Still to come: printing with the printer's own fonts, and more speed on an 8088. Commands that aren't ready are grey in the menus.

## What you need

Any DOS PC from the 8088 on, with 384 KB of memory. A mouse is optional. Copy `EP.EXE` and you are done; the folder `printers` beside it adds
more fonts.

It suits its looks to the graphics card. The same menu on three of them:

| VGA | CGA | Hercules |
|---|---|---|
| ![The File menu on a VGA card, in color](docs/pictures/vga.png) | ![The File menu on a CGA card, in its 16 fixed colors](docs/pictures/cga.png) | ![The File menu on a Hercules card, in green on black, with underlined shortcut letters](docs/pictures/hercules.png) |

- **8088 and 8086:** it keeps up with your typing.
- **CGA:** no "snow" while the screen changes.
- **MDA and Hercules:** shortcut letters are bright and underlined, and what is chosen stands on a light bar.

It has been tried only in the DOSBox-X emulator so far, not on a real PC.

**Keep a copy of documents that matter to you.** Saving also keeps the previous version, with the ending `.BAK`.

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
