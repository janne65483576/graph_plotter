#include <stdio.h>
#include <raylib.h>
#include <string.h>
#include <stdlib.h>

#define INDICATOR_HEIGHT 15
#define FONT_SIZE 17

typedef struct
{
    double m;
    double b;
}LinearGraph;

typedef struct
{
    int screen_width, screen_height;
    int pixel_per_unit_x, pixel_per_unit_y;
}ScreenParameters;

#define INDICATOR_NUM_X 20
#define INDICATOR_NUM_Y 20
void drawGrid(ScreenParameters *p)
{
    int screen_width_half  = p->screen_width  / 2;
    int screen_height_half = p->screen_height / 2;

    // tow grid lines
    DrawLine(0, screen_height_half, p->screen_width, screen_height_half, BLACK);
    DrawLine(screen_width_half, 0, screen_width_half, p->screen_height, BLACK);
    
    // x indicators
    for (int x_coord = p->screen_width / INDICATOR_NUM_X; x_coord < screen_width_half; x_coord += p->screen_width / INDICATOR_NUM_X)
    {
        DrawLine(screen_width_half + x_coord, screen_height_half - INDICATOR_HEIGHT / 2, screen_width_half + x_coord, screen_height_half + INDICATOR_HEIGHT / 2, BLACK);
        char *num_str = TextFormat("%.2f", (float)x_coord / p->pixel_per_unit_x);
        DrawText(num_str, screen_width_half + x_coord - MeasureText(num_str, FONT_SIZE) / 2, screen_height_half + INDICATOR_HEIGHT / 2, FONT_SIZE, BLACK);
        
        DrawLine(screen_width_half - x_coord, screen_height_half - INDICATOR_HEIGHT / 2, screen_width_half - x_coord, screen_height_half + INDICATOR_HEIGHT / 2, BLACK);
        num_str = TextFormat("%.2f", -(float)x_coord / p->pixel_per_unit_x);
        DrawText(num_str, screen_width_half - x_coord - MeasureText(num_str, FONT_SIZE) / 2, screen_height_half + INDICATOR_HEIGHT / 2, FONT_SIZE, BLACK);
        
    }

    // y indicators
    for (int y_coord = p->screen_height / INDICATOR_NUM_Y; y_coord < screen_height_half; y_coord += p->screen_height / INDICATOR_NUM_Y)
    {
        DrawLine(screen_width_half - INDICATOR_HEIGHT / 2, screen_height_half + y_coord, screen_width_half + INDICATOR_HEIGHT / 2, screen_height_half + y_coord, BLACK);
        DrawText(TextFormat("%.2f", -(float)y_coord / p->pixel_per_unit_y), screen_width_half + INDICATOR_HEIGHT / 2 + 3, screen_height_half + y_coord - FONT_SIZE / 2, FONT_SIZE, BLACK);

        DrawLine(screen_width_half - INDICATOR_HEIGHT / 2, screen_height_half - y_coord, screen_width_half + INDICATOR_HEIGHT / 2, screen_height_half - y_coord, BLACK);
        DrawText(TextFormat("%.2f", (float)y_coord / p->pixel_per_unit_y), screen_width_half + INDICATOR_HEIGHT / 2 + 3, screen_height_half - y_coord - FONT_SIZE / 2, FONT_SIZE, BLACK);
    }
}

// the size is in units
#define STEP_SIZE_X 2
#define STEP_SIZE_Y 2

void drawGridResizable(ScreenParameters *p)
{
    int screen_width_half  = p->screen_width  / 2;
    int screen_height_half = p->screen_height / 2;

    // tow grid lines
    DrawLine(0, screen_height_half, p->screen_width, screen_height_half, BLACK);
    DrawLine(screen_width_half, 0, screen_width_half, p->screen_height, BLACK);

    // x indicators
    for (int x_coord = STEP_SIZE_X * p->pixel_per_unit_x; x_coord < screen_width_half; x_coord += STEP_SIZE_X * p->pixel_per_unit_x)
    {
        DrawLine(screen_width_half + x_coord, screen_height_half - INDICATOR_HEIGHT / 2, screen_width_half + x_coord, screen_height_half + INDICATOR_HEIGHT / 2, BLACK);
        char *num_str = TextFormat("%.2f", (float)x_coord / p->pixel_per_unit_x);
        DrawText(num_str, screen_width_half + x_coord - MeasureText(num_str, FONT_SIZE) / 2, screen_height_half + INDICATOR_HEIGHT / 2, FONT_SIZE, BLACK);
        
        DrawLine(screen_width_half - x_coord, screen_height_half - INDICATOR_HEIGHT / 2, screen_width_half - x_coord, screen_height_half + INDICATOR_HEIGHT / 2, BLACK);
        num_str = TextFormat("%.2f", -(float)x_coord / p->pixel_per_unit_x);
        DrawText(num_str, screen_width_half - x_coord - MeasureText(num_str, FONT_SIZE) / 2, screen_height_half + INDICATOR_HEIGHT / 2, FONT_SIZE, BLACK);
        
    }

    // y indicators
    for (int y_coord = STEP_SIZE_Y * p->pixel_per_unit_y; y_coord < screen_height_half; y_coord += STEP_SIZE_Y * p->pixel_per_unit_y)
    {
        DrawLine(screen_width_half - INDICATOR_HEIGHT / 2, screen_height_half + y_coord, screen_width_half + INDICATOR_HEIGHT / 2, screen_height_half + y_coord, BLACK);
        DrawText(TextFormat("%.2f", -(float)y_coord / p->pixel_per_unit_y), screen_width_half + INDICATOR_HEIGHT / 2 + 3, screen_height_half + y_coord - FONT_SIZE / 2, FONT_SIZE, BLACK);

        DrawLine(screen_width_half - INDICATOR_HEIGHT / 2, screen_height_half - y_coord, screen_width_half + INDICATOR_HEIGHT / 2, screen_height_half - y_coord, BLACK);
        DrawText(TextFormat("%.2f", (float)y_coord / p->pixel_per_unit_y), screen_width_half + INDICATOR_HEIGHT / 2 + 3, screen_height_half - y_coord - FONT_SIZE / 2, FONT_SIZE, BLACK);
    }
}

void renderGraph(LinearGraph *graph, int screen_width, int screen_height, int pixel_per_unit_x, int pixel_per_unit_y)
{
    Vector2 starting_point = {screen_width / 2, screen_height / 2 - graph->b * pixel_per_unit_y};
    
    Vector2 last_point = starting_point;
    Vector2 next_point = {0, 0};
        
    for (int x = 1; next_point.x < screen_width && next_point.x >= 0 && next_point.y < screen_height && next_point.y >= 0; x++)
    {
        next_point.x = screen_width / 2 + x * pixel_per_unit_x;
        next_point.y = screen_height / 2 - (graph->m * x + graph->b) * pixel_per_unit_y;

        DrawLineV(last_point, next_point, BLACK);
        last_point = next_point;
    }

    last_point = starting_point;
    next_point.x = 0;
    next_point.y = 0;

    for (int x = -1; next_point.x < screen_width && next_point.x >= 0 && next_point.y < screen_height && next_point.y >= 0; x--)
    {
        next_point.x = screen_width / 2 + x * pixel_per_unit_x;
        next_point.y = screen_height / 2 - (graph->m * x + graph->b) * pixel_per_unit_y;

        DrawLineV(last_point, next_point, BLACK);
        last_point = next_point;
    }

    //DrawPixel(screen_width / 2 + X * pixel_per_unit_x, screen_height / 2 - Y * pixel_per_unit_y, 10, BLACK);
}

int main() 
{
    ScreenParameters s_param =
    {
        .screen_width  = 800,
        .screen_height = 800,

        .pixel_per_unit_x = 40,
        .pixel_per_unit_y = 40,
    };

    LinearGraph graph = {2, 1};

    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(s_param.screen_width, s_param.screen_height, "Graph Plotter");

    SetTargetFPS(60);

    while(!WindowShouldClose())
    {   
        s_param.screen_width  = GetScreenWidth();
        s_param.screen_height = GetScreenHeight();

        BeginDrawing();
            drawGridResizable(&s_param);
            renderGraph(&graph, s_param.screen_width, s_param.screen_height, s_param.pixel_per_unit_x, s_param.pixel_per_unit_y);
            ClearBackground(RAYWHITE);
        EndDrawing();
    }

    CloseWindow();

    return 0;
}