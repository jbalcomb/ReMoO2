/* FIELDSAV.C - save / restore the input-field state of the engine around a popup (Master of Orion II 1.31,
   D:\MOX\FIELDSAV.C). Reconstructed from ORION2.EXE. Function names and the engine globals with their types are
   Simtex's (debug info: F:\WLIBS\fields\fields.c); the save-area struct and its field names are ours. */

struct s_fields { char data[55]; };     /* engine field record (fields.c: struct s_fields, 55 bytes) */

struct s_field_stats {                  /* ours: the saved state, 18 bytes */
    short fields_count;
    short input_delay;
    short down_mouse_button;
    short auto_input_variable;
    short input_field_active;
    short active_input_field_number;
    short max_fields_count;
    struct s_fields *fields;
};

extern short fields_count;
extern short input_delay;
extern short down_mouse_button;
extern short auto_input_variable;
extern short input_field_active;
extern short active_input_field_number;
extern short max_fields_count;
extern struct s_fields *fields;
void Clear_Fields(void);

void Save_Field_Stats(struct s_field_stats *s)
{
    s->fields_count = fields_count;
    s->input_delay = input_delay;
    s->down_mouse_button = down_mouse_button;
    s->auto_input_variable = auto_input_variable;
    s->input_field_active = input_field_active;
    s->active_input_field_number = active_input_field_number;
    s->max_fields_count = max_fields_count;
    s->fields = fields;
    fields = fields + fields_count;
    max_fields_count -= fields_count;
    Clear_Fields();
}

void Restore_Field_Stats(struct s_field_stats *s)
{
    fields_count = s->fields_count;
    input_delay = s->input_delay;
    down_mouse_button = s->down_mouse_button;
    auto_input_variable = s->auto_input_variable;
    input_field_active = s->input_field_active;
    active_input_field_number = s->active_input_field_number;
    fields = s->fields;
    max_fields_count = s->max_fields_count;
}
