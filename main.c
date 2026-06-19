#include <raylib.h>
#include <raymath.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 1000
#define HEIGHT 800
#define FPS 60

typedef struct {
  double radius;
  Color color;
  Vector2 pose;
  Vector2 max_pose;
  Vector2 diff;
} circle_info;

// later one have a higher priority
// go from last to current, to see if covered, if covered at where the mouse is,
// then don't move
bool canDrag(int current, Vector2 mouse_pose, circle_info **list, int len) {
  for (int i = len - 1; i >= current; i--) {
  }
}

// TODO: deal with the priority and layers
// maybe need circle's list to detect which one is on the top and if covered
// void dragCircle(circle_info *info, circle_info **list, int len) {
//   if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
//     Vector2 pose = GetMousePosition();
//     if (Vector2Distance(pose, info->pose) <= info->radius) {
//       info->dragged = true;
//
//       info->diff = Vector2Subtract(info->pose, pose);
//     }
//   }
//   if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
//     info->dragged = false;
//   }
//
//   if (info->dragged == true) {
//     info->pose = Vector2Add(GetMousePosition(), info->diff);
//     info->pose.x = Clamp(info->pose.x, 0, info->max_pose.x);
//     info->pose.y = Clamp(info->pose.y, 0, info->max_pose.y);
//   }
//
//   DrawCircle(info->pose.x, info->pose.y, info->radius, info->color);
// }

void circleList(int *dragged, circle_info **list, int len) {
  if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
    Vector2 pose = GetMousePosition();
    for (int i = len - 1; i >= 0; i--) {
      if (Vector2Distance(pose, list[i]->pose) <= list[i]->radius) {
        *dragged = i;
        list[i]->diff = Vector2Subtract(list[i]->pose, pose);
        break;
      }
    }
  }
  if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
    *dragged = -1;
  }
  if (*dragged >= 0) {
    list[*dragged]->pose = Vector2Add(GetMousePosition(), list[*dragged]->diff);
    list[*dragged]->pose.x =
        Clamp(list[*dragged]->pose.x, 0, list[*dragged]->max_pose.x);
    list[*dragged]->pose.y =
        Clamp(list[*dragged]->pose.y, 0, list[*dragged]->max_pose.y);
  }

  for (int i = 0; i < len; i++) {
    DrawCircle(list[i]->pose.x, list[i]->pose.y, list[i]->radius,
               list[i]->color);
  }
}

Vector2 intefere_point(int light, double theta, circle_info **list, int len) {
  double maxLen = 9999;

  double dx = cos(theta);
  double dy = sin(theta);

  Vector2 center = list[light]->pose;

  for (int i = 0; i < len; i++) {

    if (i == light) {
      continue;
    }

    double mx = center.x - list[i]->pose.x;
    double my = center.y - list[i]->pose.y;

    double r = list[i]->radius;

    double b = 2 * (mx * dx + my * dy);
    double c = mx * mx + my * my - r * r;

    double delta = b * b - 4 * c;

    if (delta < 0) {
      continue;
    }

    double sqrt_delta = sqrt(delta);

    double t1 = (-b - sqrt_delta) / 2;
    double t2 = (-b + sqrt_delta) / 2;

    if (t1 < 0 && t2 < 0) {
      continue;
    }

    double smaller = (t1 < t2) ? t1 : t2;
    if (smaller < 0.0) {
      smaller = (t1 < t2) ? t2 : t1;
    }

    if (smaller < maxLen) {
      maxLen = smaller;
    }
  }

  double x = center.x + maxLen * dx;
  double y = center.y + maxLen * dy;

  return (Vector2){.x = x, .y = y};
}

void renderShine(int light, circle_info **list, int len) {
  int step_count = 360;
  for (int i = 0; i < step_count; i++) {
    double theta = 2 * M_PI / step_count * i;
    Vector2 center = list[light]->pose;
    Vector2 p = intefere_point(light, theta, list, len);
    DrawLineV(center, p, GOLD);
  }
}

int main() {
  InitWindow(WIDTH, HEIGHT, "ray-tracing");
  SetTargetFPS(FPS);

  circle_info cir1 = {
      .pose = {.x = (double)WIDTH * 0.25, .y = (double)HEIGHT * 0.25},
      .max_pose = {.x = (double)WIDTH, .y = (double)HEIGHT},
      .color = WHITE,
      .radius = 100};

  circle_info cir2 = {
      .pose = {.x = (double)WIDTH * 0.25, .y = (double)HEIGHT * 0.25},
      .max_pose = {.x = (double)WIDTH, .y = (double)HEIGHT},
      .color = BLUE,
      .radius = 50};

  circle_info cir_light = {
      .pose = {.x = (double)WIDTH * 0.75, .y = (double)HEIGHT * 0.75},
      .max_pose = {.x = (double)WIDTH, .y = (double)HEIGHT},
      .color = GOLD,
      .radius = 30};

  int len = 3;

  circle_info *circle_list[3] = {&cir1, &cir2, &cir_light};

  int dragged = -1;

  while (!WindowShouldClose()) {
    BeginDrawing();
    ClearBackground(BLACK);

    circleList(&dragged, circle_list, len);
    renderShine(2, circle_list, len);

    EndDrawing();
  }
}
