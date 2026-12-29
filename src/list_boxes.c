/* The boxes that mark words for an index and headings for a table of contents keep the C++ labels, defaults and acceptance rules. */
#include "list_boxes.h"
#include "form_fields.h"
#include "paragraph_boxes.h"
#include "memory.h"
#include <string.h>

static const char *const levels[] = {
    "Not in the contents", "Main heading", "Level 2", "Level 3", "Level 4",
    "Level 5", "Level 6", "Level 7", "Level 8", "Level 9", NULL
};
static const char mark_note[] = "The mark stays in the text but is not printed.";

typedef struct {
    BoxField fields[2];
    Editor *editor;
    uint32_t *cursor, from, to, *moved;
    int result, heading;
} MarkDraft;

/* Apply a mark and keep the form open with the core's own explanation on failure. */
static const char *mark_accept(void *context, BoxField *fields) {
    MarkDraft *draft = context;
    const char *problem = NULL;
    if (draft->heading)
        draft->result = set_heading_level(draft->editor, draft->cursor, draft->from, draft->to,
                                         choice_number(levels, fields[0].value), &problem);
    else
        draft->result = mark_index_entry(draft->editor, draft->cursor, draft->from,
                                        fields[0].value, fields[1].value, draft->moved, &problem);
    if (problem) return problem;
    return draft->result < 0 ? problem_text(draft->result) : NULL;
}

/* Offer visible selected words and insert an index mark when accepted. */
int index_entry_box(const Backdrop *backdrop, Editor *editor, uint32_t *cursor,
                    uint32_t from, uint32_t to, uint32_t *moved) {
    MarkDraft *draft = memory_resize(NULL, sizeof *draft);
    BoxExtras extras;
    int result = EDIT_NOTHING;
    if (!draft) return EDIT_NO_ROOM;
    memset(draft, 0, sizeof *draft); memset(&extras, 0, sizeof extras);
    draft->editor = editor;
    draft->cursor = cursor;
    draft->from = from;
    draft->to = to;
    draft->moved = moved;
    extras.accept = mark_accept; extras.context = draft;
    setup_field(&draft->fields[0], "&Entry", NULL, FIELD_TEXT, NULL, NULL);
    setup_field(&draft->fields[1], "&Below main entry", NULL, FIELD_TEXT, NULL, NULL);
    words_at_cursor(editor, from, to, draft->fields[0].value, sizeof draft->fields[0].value);
    if (box_form(backdrop, "Index Entry", draft->fields, 2, mark_note, &extras)) result = draft->result;
    memory_free(draft); return result;
}

/* Default ordinary paragraphs to a main heading and apply the chosen level. */
int heading_box(const Backdrop *backdrop, Editor *editor, uint32_t *cursor, uint32_t from, uint32_t to) {
    MarkDraft *draft = memory_resize(NULL, sizeof *draft);
    BoxExtras extras;
    int level, result = EDIT_NOTHING;
    if (!draft) return EDIT_NO_ROOM;
    memset(draft, 0, sizeof *draft); memset(&extras, 0, sizeof extras);
    draft->editor = editor;
    draft->cursor = cursor;
    draft->from = from;
    draft->to = to;
    draft->heading = 1;
    extras.accept = mark_accept; extras.context = draft;
    setup_field(&draft->fields[0], "&This paragraph is", NULL, FIELD_CHOICE, levels, NULL);
    level = heading_level(editor, from);
    choice_value(&draft->fields[0], level ? level : 1);
    if (box_form(backdrop, "Heading", draft->fields, 1, mark_note, &extras)) result = draft->result;
    memory_free(draft); return result;
}
