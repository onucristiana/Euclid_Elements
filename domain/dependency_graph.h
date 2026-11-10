
#ifndef DEPENDENCY_GRAPH_H
#define DEPENDENCY_GRAPH_H

#define MAX_NODES 100
#define MAX_DEPENDENCIES 20

typedef enum {
    POSTULATE,
    COMMON_NOTION,
    PROPOSITION
} NodeType;

typedef struct {
    int id;
    NodeType type;
    char title[100];

    int dependencies[MAX_DEPENDENCIES];
    int dependency_count;
} ProofNode;

typedef struct {
    ProofNode nodes[MAX_NODES];
    int node_count;
} DependencyGraph;

void graph_init(DependencyGraph *graph);

int graph_add_node(
    DependencyGraph *graph,
    int id,
    NodeType type,
    const char *title
);

int graph_add_dependency(
    DependencyGraph *graph,
    int node_id,
    int dependency_id
);

const ProofNode *graph_find_node(
    const DependencyGraph *graph,
    int id
);

#endif
