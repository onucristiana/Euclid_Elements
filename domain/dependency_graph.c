
#include "dependency_graph.h"

#include <stddef.h>
#include <string.h>

// Initialize an empty dependency graph
void graph_init(DependencyGraph *graph) {
    if (graph == NULL) {
        return;
    }

    graph->node_count = 0;
}

// Find a node by its unique ID
const ProofNode *graph_find_node(
    const DependencyGraph *graph,
    int id
) {
    if (graph == NULL) {
        return NULL;
    }

    for (int i = 0; i < graph->node_count; i++) {
        if (graph->nodes[i].id == id) {
            return &graph->nodes[i];
        }
    }

    return NULL;
}

// Add a new node to the graph
// Returns 1 on success, 0 on failure
int graph_add_node(
    DependencyGraph *graph,
    int id,
    NodeType type,
    const char *title
) {
    if (graph == NULL || title == NULL) {
        return 0;
    }

    if (id <= 0 || title[0] == '\0') {
        return 0;
    }

    if (type != POSTULATE &&
        type != COMMON_NOTION &&
        type != PROPOSITION) {
        return 0;
    }

    if (graph->node_count >= MAX_NODES) {
        return 0;
    }

    if (graph_find_node(graph, id) != NULL) {
        return 0;
    }

    ProofNode *node = &graph->nodes[graph->node_count];

    node->id = id;
    node->type = type;
    node->dependency_count = 0;

    size_t i = 0;

    while (i < sizeof(node->title) - 1 && title[i] != '\0') {
        node->title[i] = title[i];
        i++;
    }

    node->title[i] = '\0';

    graph->node_count++;

    return 1;
}

// Check whether start_id depends directly or indirectly on target_id
static int graph_reaches(
    const DependencyGraph *graph,
    int start_id,
    int target_id
) {
    if (start_id == target_id) {
        return 1;
    }

    const ProofNode *node = graph_find_node(graph, start_id);

    if (node == NULL) {
        return 0;
    }

    for (int i = 0; i < node->dependency_count; i++) {
        if (graph_reaches(graph, node->dependencies[i], target_id)) {
            return 1;
        }
    }

    return 0;
}

// Add a dependency between two existing nodes
// Returns 1 on success, 0 on failure
int graph_add_dependency(
    DependencyGraph *graph,
    int node_id,
    int dependency_id
) {
    if (graph == NULL) {
        return 0;
    }

    if (node_id == dependency_id) {
        return 0;
    }

    ProofNode *node = NULL;

    for (int i = 0; i < graph->node_count; i++) {
        if (graph->nodes[i].id == node_id) {
            node = &graph->nodes[i];
            break;
        }
    }

    if (node == NULL || graph_find_node(graph, dependency_id) == NULL) {
        return 0;
    }

    if (node->dependency_count >= MAX_DEPENDENCIES) {
        return 0;
    }

    for (int i = 0; i < node->dependency_count; i++) {
        if (node->dependencies[i] == dependency_id) {
            return 0;
        }
    }

    // Adding node_id -> dependency_id must not create a cycle
    if (graph_reaches(graph, dependency_id, node_id)) {
        return 0;
    }

    node->dependencies[node->dependency_count] = dependency_id;
    node->dependency_count++;

    return 1;
}
