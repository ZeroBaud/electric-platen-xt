/* File > Save as PDF: writes the pages to a PDF file, whichever printer is chosen. */
#include "pdf_command.h"
#include "pc_speed.h"
#include "pdf_file.h"
#include "picture_file.h"
#include "printer.h"
#include "progress.h"
#include "store.h"
#include "view_settings.h"
#include <string.h>

/* Finds a linked picture. */
static int find_picture(void *context, const char *name, char *path, size_t room) {
    const Window *window = context;
    return picture_find(name, window->path, path, room);
}

/* Writes the file with the fonts of the PDF printer. Returns what went wrong, or NULL. */
static const char *write_file(Window *window, const char *path, int *was_stopped) {
    PdfWishes wishes;
    PrintPages *pages;
    const char *problem = printer_breaks(1);
    if (problem) return problem;
    pages = print_begin_kept(&window->editor->document, &window->kept_pages); /* It sees by itself whether those are of use. */
    if (!pages) return "There isn't enough memory for that.";
    wishes.title = file_name(window->path);
    wishes.context = window;
    wishes.find_picture = find_picture;
    wishes.begin_page = progress_page;
    wishes.must_stop = progress_step;
    progress_begin("Save as PDF", print_all_known(pages) ? print_known(pages) : 0);
    print_watch(pages, progress_step);
    problem = pdf_write(pages, path, &wishes, was_stopped);
    print_end(pages);
    return problem;
}

/* Proposes the document's name with another ending. */
static void propose_name(const Window *window, char *path) {
    char *name, *ending;
    strcpy(path, window->path);
    if (!*path) return;
    name = path + (file_name(path) - path);
    ending = strrchr(name, '.');
    if (ending && ending != name) *ending = 0;
    if (strlen(path) + 5 < PATH_ROOM) strcat(path, ".PDF");
    else *path = 0;
}

/* Lets the user choose the file. */
static int choose_file(Window *window, char *path) {
    Backdrop backdrop = window_backdrop(window);
    int is_text = 0, done;
    propose_name(window, path);
    done = file_box(&backdrop, BOX_SAVE_PDF, path, &is_text);
    redraw_all(window);
    return done && may_replace(window, path, "Save as PDF");
}

/* 1 if a file is the description of the PDF printer, as DOS writes its name or as others do. */
static int is_pdf_printer(const char *file) { return !strcmp(file, "pdf.epf") || !strcmp(file, "PDF.EPF"); }

/* How many printed pages there are, if that was worked out ahead for the PDF printer; or 0. */
static unsigned known_pages(const Window *window) {
    const KeptSheets *kept = &window->kept_pages;
    if (!kept->is_valid || !kept->is_settled || kept->has_edits) return 0;
    return is_pdf_printer(kept->printer) ? kept->known : 0;
}

/* Tells who has a slow PC how long it takes. Returns 0 if they would rather not. */
static int may_take_long(Window *window) {
    enum { SECONDS_8088 = 23, SECONDS_286 = 3, WORTH_ASKING = 60 }; /* For a page, timed in an emulator. */
    static const char *const buttons[] = {"&Save", "&Cancel", NULL};
    const unsigned pages = known_pages(window);
    const int is_8088 = pc_speed == PC_IS_8088;
    const uint32_t seconds = (uint32_t)pages * (is_8088 ? SECONDS_8088 : pc_speed == PC_IS_286 ? SECONDS_286 : 0);
    char text[128] = "";
    if (!is_8088 && seconds < WORTH_ASKING) return 1;
    if (pages) {
        strcpy(text, "This document has ");
        add_digits(text, pages);
        strcat(text, pages == 1 ? " page. " : " pages. ");
    }
    strcat(text, "On this PC the PDF file takes about ");
    if (pages) progress_add_time(text, seconds);
    else strcat(text, "half a minute for each page");
    strcat(text, ". Esc stops it.");
    return show_box(window, "Save as PDF", text, buttons, 0) == 0;
}

void pdf_command(Window *window) {
    char *path = memory_resize(NULL, PATH_ROOM), before[PRINTER_NAME_ROOM];
    const char *problem = NULL;
    int was_stopped = 0;
    if (!path) { window->message = "There isn't enough memory for that."; return; }
    if (choose_file(window, path) && may_take_long(window)) {
        store_make_room();
        strcpy(before, printer_file());
        printer_breaks(0);
        problem = printer_choose(is_pdf_printer(before) ? before : "pdf.epf"); /* The same name, so that pages worked out ahead still hold. */
        if (!problem) problem = write_file(window, path, &was_stopped);
        printer_breaks(0);
        if (*before) printer_choose(before);
        printer_breaks(0);
        store_take_back();
        redraw_all(window);
        if (problem) show_problem(window, "Save as PDF", problem);
        else {
            window->notice[0] = 0;
            append_text(window->notice, sizeof window->notice, was_stopped ? "No PDF file was written" : "Saved ");
            if (!was_stopped) append_text(window->notice, sizeof window->notice, file_name(path));
            window->message = window->notice;
        }
    }
    memory_free(path);
}
