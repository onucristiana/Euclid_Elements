
#include "graph_view.h"
#include "raylib.h"

#include <stddef.h>

#define NODE_WIDTH 120
#define NODE_HEIGHT 50

typedef struct {
    int id;
    Rectangle bounds;
} NodePosition;

// Fixed positions for our first three nodes
static const NodePosition positions[] = {
    {1,   {35, 180, NODE_WIDTH, NODE_HEIGHT}},
    {3,   {185, 180, NODE_WIDTH, NODE_HEIGHT}},
    {101, {110, 340, NODE_WIDTH, NODE_HEIGHT}}
};

#define POSITION_COUNT (sizeof(positions) / sizeof(positions[0]))

// Find the rectangle associated with a node
static const Rectangle *find_node_bounds(int id) {
    for (size_t i = 0; i < POSITION_COUNT; i++) {
        if (positions[i].id == id) {
            return &positions[i].bounds;
        }
    }

    return NULL;
}

// Create the initial graph
void graph_view_init(GraphView *view) {
    if (view == NULL) {
        return;
    }

    graph_init(&view->graph);

    graph_add_node(&view->graph, 1, POSTULATE, "Postulate 1");
    graph_add_node(&view->graph, 3, POSTULATE, "Postulate 3");
    graph_add_node(&view->graph, 101, PROPOSITION, "Proposition I.1");

    graph_add_dependency(&view->graph, 101, 1);
    graph_add_dependency(&view->graph, 101, 3);

    view->selected_node_id = 101;
}

// Handle mouse selection
void graph_view_update(GraphView *view) {
    if (view == NULL) {
        return;
    }

    if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        return;
    }

    Vector2 mouse = GetMousePosition();

    for (size_t i = 0; i < POSITION_COUNT; i++) {
        if (CheckCollisionPointRec(mouse, positions[i].bounds)) {
            view->selected_node_id = positions[i].id;
            return;
        }
    }
}

// Draw graph connections and nodes
void graph_view_draw(const GraphView *view) {
    if (view == NULL) {
        return;
    }

    // Draw dependency edges
    for (int i = 0; i < view->graph.node_count; i++) {
        const ProofNode *node = &view->graph.nodes[i];
        const Rectangle *node_bounds = find_node_bounds(node->id);

        if (node_bounds == NULL) {
            continue;
        }

        for (int j = 0; j < node->dependency_count; j++) {
            const Rectangle *dependency_bounds =
                find_node_bounds(node->dependencies[j]);

            if (dependency_bounds == NULL) {
                continue;
            }

            Vector2 start = {
                dependency_bounds->x + dependency_bounds->width / 2,
                dependency_bounds->y + dependency_bounds->height
            };

            Vector2 end = {
                node_bounds->x + node_bounds->width / 2,
                node_bounds->y
            };

            DrawLineEx(start, end, 2, GRAY);
        }
    }

    // Draw nodes
    for (int i = 0; i < view->graph.node_count; i++) {
        const ProofNode *node = &view->graph.nodes[i];
        const Rectangle *bounds = find_node_bounds(node->id);

        if (bounds == NULL) {
            continue;
        }

        Color background = LIGHTGRAY;

        if (node->type == POSTULATE) {
            background = SKYBLUE;
        } else if (node->type == PROPOSITION) {
            background = GREEN;
        }

        if (node->id == view->selected_node_id) {
            background = GOLD;
        }

        DrawRectangleRec(*bounds, background);
        DrawRectangleLinesEx(*bounds, 2, DARKGRAY);

        DrawText(
            node->title,
            (int)bounds->x + 8,
            (int)bounds->y + 17,
            14,
            BLACK
        );
    }
}
