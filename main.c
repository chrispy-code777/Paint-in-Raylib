#include "raylib.h" 
#define RAYGUI_IMPLEMENTATION
#include "raygui.h"

#define BACKGROUND_BLUE (Color){197, 207, 223, 255}
#define RIBBON_GREY (Color){245, 246, 247, 255}
#define RIBBON_GREY_2 (Color){217, 217, 218, 255}
#define FILE_BLUE (Color){24, 121, 202, 255}

#define WIDTH 1000
#define HEIGHT 600

#define DEFAULT_CANVAS_WIDTH 100
#define DEFAULT_CANVAS_HEIGHT 100

#define MAX(a, b) ((a) > (b) ? (a) : (b))

Image canvas;
static Texture2D canvas_texture = {0};

typedef enum {
    UNSELECTED,
    SELECTED,
    INVISIBLE
}ButtonStyle;

void set_style(ButtonStyle style);

typedef enum {
    NONE,
    HORIZONTAL, 
    VERTICAL,
    BOTH
} ResizeState;

static int color_mode = 0;

Color color_panel[30] = {0};

void init_colors(Color* color_panel);

Color fg_color = BLACK;
Color bg_color = WHITE;

int main(void) {
    InitWindow(WIDTH, HEIGHT, "Paint");
    SetWindowState(FLAG_WINDOW_RESIZABLE);

    SetTraceLogLevel(LOG_WARNING);

    SetMouseCursor(MOUSE_CURSOR_DEFAULT);

    canvas = GenImageColor(DEFAULT_CANVAS_WIDTH, DEFAULT_CANVAS_HEIGHT, RED);
    canvas_texture = LoadTextureFromImage(canvas);

    SetTargetFPS(60);

    init_colors(&color_panel);

    while (!WindowShouldClose()) {
        Vector2 mouse = GetMousePosition();
        Vector2 mouse_off = {mouse.x - 5 , mouse.y - (23+93+5)};
        static Vector2 last_mouse_pos = {-100, -100};

        int resize_width = 3;

        static ResizeState resize_passive = NONE;
        static ResizeState resize_active = NONE;
        
        static int current_cursor = -1;
        int new_cursor = MOUSE_CURSOR_DEFAULT;
        if (IsMouseButtonUp(MOUSE_BUTTON_LEFT)) {
            if (CheckCollisionPointRec(mouse_off, (Rectangle){canvas.width-resize_width, 0, 2*resize_width, canvas.height-resize_width})) {
                new_cursor = MOUSE_CURSOR_RESIZE_EW;
                resize_passive = HORIZONTAL;
            }else if (CheckCollisionPointRec(mouse_off, (Rectangle){0, canvas.height-resize_width, canvas.width-resize_width, 2*resize_width})) {
                new_cursor = MOUSE_CURSOR_RESIZE_NS;
                resize_passive = VERTICAL;
            }else if (CheckCollisionPointRec(mouse_off, (Rectangle){canvas.width-resize_width, canvas.height-resize_width, 2*resize_width, 2*resize_width})) {
                new_cursor = MOUSE_CURSOR_RESIZE_ALL;
                resize_passive = BOTH;
            }else {
                resize_passive = NONE;
            }

            if (new_cursor != current_cursor) {
                SetMouseCursor(new_cursor);
                current_cursor = new_cursor;
            }
        }

        static Rectangle new_canvas = {0};
        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)&&(resize_passive != NONE)){
            if (resize_active == NONE) {
                resize_active = resize_passive;
            }
            int new_width = canvas.width;
            int new_height = canvas.height;
            switch (resize_active) {
                case HORIZONTAL: {
                    new_width = MAX(mouse_off.x, 1);

                }break;
                case VERTICAL: {
                    new_height = MAX(mouse_off.y, 1);
                }break;
                case BOTH: {
                    new_width = MAX(mouse_off.x, 1);
                    new_height = MAX(mouse_off.y, 1);
                }
            }
            new_canvas.height = new_height;
            new_canvas.width = new_width;
            
        }

        if ((resize_active != NONE)&&(IsMouseButtonUp(MOUSE_BUTTON_LEFT))) {
            resize_active = NONE;
            ImageResizeCanvas(&canvas, new_canvas.width, new_canvas.height, 0, 0, bg_color);

            UnloadTexture(canvas_texture);
            canvas_texture = LoadTextureFromImage(canvas);
        }

        if ((IsMouseButtonDown(MOUSE_BUTTON_LEFT))&&(CheckCollisionPointRec(mouse_off, (Rectangle){0, 0, canvas.width, canvas.height}))&&(!resize_active)){
            ImageDrawPixelV(&canvas, mouse_off, fg_color);  

            if (last_mouse_pos.x >= 0 && last_mouse_pos.y >= 0) {
                ImageDrawLineV(&canvas, last_mouse_pos, mouse_off, fg_color);
                UpdateTexture(canvas_texture, canvas.data);
            }

            last_mouse_pos = mouse_off;
        } else {
            last_mouse_pos = (Vector2){-100, -100};
        }

        BeginDrawing();
            ClearBackground(BACKGROUND_BLUE);

            // Main Top Section
            DrawRectangle(0, 0, GetScreenWidth(), 23, WHITE);
            DrawRectangle(0, 23, GetScreenWidth(), 93, RIBBON_GREY);
            DrawRectangleLines(0, 23, GetScreenWidth()+1, 93, RIBBON_GREY_2);

            // Tabs 
            DrawRectangle(0, 0, 56, 23, FILE_BLUE);
            DrawRectangle(56, 0, 58, 24, RIBBON_GREY_2);
            DrawRectangle(57, 1, 56, 23, RIBBON_GREY);           

            GuiSetStyle(BUTTON, BORDER_WIDTH, 1);

            if (color_mode == 0) {
                set_style(SELECTED);
                GuiButton((Rectangle){650, 23+5, 42, 66}, "");     
                
                set_style(UNSELECTED);
                if (GuiButton((Rectangle){650+42, 23+5, 42, 66}, "")) {
                    color_mode = 1;
                }
            }

            if (color_mode == 1) {
                set_style(SELECTED);
                GuiButton((Rectangle){650+42, 23+5, 42, 66}, "");     
                
                set_style(UNSELECTED);
                if (GuiButton((Rectangle){650, 23+5, 42, 66}, "")) {
                    color_mode = 0;
                }
            }

            DrawRectangleLinesEx((Rectangle){650+5, 23+5+3, 32, 32}, 1.0f, (Color){127, 127, 127, 255});
            DrawRectangleRec((Rectangle){650+5+2, 23+5+3+2, 28, 28}, fg_color);

            DrawRectangleLinesEx((Rectangle){650+42+9, 23+5+7, 24, 24}, 1.0f, (Color){127, 127, 127, 255});
            DrawRectangleRec((Rectangle){650+42+9+2, 23+5+7+2, 20, 20}, bg_color);

            // Color Panel          
            for(int row = 0; row < 3; row++){
                int row_height = 22;
                int y = 23+5+1 + row*row_height;
                for(int col = 0; col < 10; col++){
                    int col_width = 22;
                    int x = 650+85 + col*col_width;
                    Color c = color_panel[row*10 + col];

                    set_style(INVISIBLE);
                    if(GuiButton((Rectangle){x, y, 20, 20},"")){
                        if (color_mode == 0) fg_color = c;
                        if (color_mode == 1) bg_color = c;
                    }

                    DrawRectangleLinesEx((Rectangle){x, y, 20, 20}, 1.0f, (Color){159, 159, 159, 255});
                    DrawRectangleLinesEx((Rectangle){x+1, y+1, 18, 18}, 1.0f, WHITE);
                    DrawRectangleRec((Rectangle){x+2, y+2, 16, 16}, c);                     

                }
            }

            // Canvas
            DrawTexture(canvas_texture, 5, 23+93+5, WHITE);
            if (resize_active != NONE) {
                DrawRectangleLines(5, 23+93+5, new_canvas.width, new_canvas.height, BLACK);
            }

        EndDrawing();
    }

    UnloadImage(canvas);
    CloseWindow();

    return 0;
}

void set_style(ButtonStyle style){
    switch(style) {
        case SELECTED: {
            GuiSetStyle(BUTTON, BORDER_COLOR_NORMAL, ColorToInt((Color){99, 159, 225, 255}));
            GuiSetStyle(BUTTON, BASE_COLOR_NORMAL, ColorToInt((Color){200, 223, 246, 255}));
            GuiSetStyle(BUTTON, BORDER_COLOR_FOCUSED, ColorToInt((Color){122, 173, 228, 255}));
            GuiSetStyle(BUTTON, BASE_COLOR_FOCUSED, ColorToInt((Color){212, 229, 246, 255}));
        }break;
        case UNSELECTED: {
            GuiSetStyle(BUTTON, BORDER_COLOR_NORMAL, ColorToInt((Color){0, 0, 0, 0}));
            GuiSetStyle(BUTTON, BASE_COLOR_NORMAL, ColorToInt((Color){0, 0, 0, 0}));
            GuiSetStyle(BUTTON, BORDER_COLOR_FOCUSED, ColorToInt((Color){163, 204, 247, 255}));
            GuiSetStyle(BUTTON, BASE_COLOR_FOCUSED, ColorToInt((Color){231, 238, 246, 255}));
        }break;
        case INVISIBLE: {
            GuiSetStyle(BUTTON, BORDER_COLOR_NORMAL, ColorToInt((Color){0, 0, 0, 0}));
            GuiSetStyle(BUTTON, BASE_COLOR_NORMAL, ColorToInt((Color){0, 0, 0, 0}));
            GuiSetStyle(BUTTON, BORDER_COLOR_FOCUSED, ColorToInt((Color){0, 0, 0, 0}));
            GuiSetStyle(BUTTON, BASE_COLOR_FOCUSED, ColorToInt((Color){0, 0, 0, 0}));            
        }
    }
    GuiSetStyle(BUTTON, BORDER_COLOR_PRESSED, ColorToInt((Color){99, 159, 225, 255}));
    GuiSetStyle(BUTTON, BASE_COLOR_PRESSED, ColorToInt((Color){200, 223, 246, 255}));
}

void init_colors(Color* color_panel){
    color_panel[0] = BLACK;
    color_panel[1] = (Color){ 126,  126,  126,  255};
    color_panel[2] = (Color){ 135,    0,   27,  255};
    color_panel[3] = (Color){ 237,   24,   41,  255};
    color_panel[4] = (Color){ 255,  126,   52,  255};
    color_panel[5] = (Color){ 255,  244,   61,  255};
    color_panel[6] = (Color){  39,  178,   85,  255};
    color_panel[7] = (Color){  10,  159,  228,  255};
    color_panel[8] = (Color){  66,   66,  199,  255};
    color_panel[9] = (Color){ 161,   69,  160,  255};
}
