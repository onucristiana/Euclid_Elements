
#ifndef GRAPH_VIEW_H
#define GRAPH_VIEW_H

#include "../domain/dependency_graph.h"

typedef struct {
    DependencyGraph graph;
    int selected_node_id;
} GraphView;

void graph_view_init(GraphView *view);
void graph_view_update(GraphView *view);
void graph_view_draw(const GraphView *view);

#endif
