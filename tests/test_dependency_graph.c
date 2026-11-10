
#include "../domain/dependency_graph.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stddef.h>

// Creates a graph containing three nodes
static DependencyGraph create_test_graph(void) {
    DependencyGraph graph;
    graph_init(&graph);

    assert(graph_add_node(&graph, 1, POSTULATE, "Postulate 1"));
    assert(graph_add_node(&graph, 3, POSTULATE, "Postulate 3"));
    assert(graph_add_node(&graph, 101, PROPOSITION, "Proposition I.1"));

    return graph;
}

// ---------- INITIALIZATION ----------

static void test_graph_init(void) {
    DependencyGraph graph;
    graph.node_count = 10;

    graph_init(&graph);

    assert(graph.node_count == 0);
}

static void test_graph_init_null(void) {
    graph_init(NULL);
}

// ---------- FIND NODE ----------

static void test_find_existing_node(void) {
    DependencyGraph graph = create_test_graph();

    const ProofNode *node = graph_find_node(&graph, 101);

    assert(node != NULL);
    assert(node->id == 101);
    assert(node->type == PROPOSITION);
    assert(strcmp(node->title, "Proposition I.1") == 0);
}

static void test_find_missing_node(void) {
    DependencyGraph graph = create_test_graph();

    assert(graph_find_node(&graph, 999) == NULL);
}

static void test_find_null_graph(void) {
    assert(graph_find_node(NULL, 1) == NULL);
}

// ---------- ADD NODE ----------

static void test_add_node_success(void) {
    DependencyGraph graph;
    graph_init(&graph);

    assert(graph_add_node(&graph, 10, COMMON_NOTION, "Common Notion 1") == 1);
    assert(graph.node_count == 1);

    const ProofNode *node = graph_find_node(&graph, 10);

    assert(node != NULL);
    assert(node->dependency_count == 0);
}

static void test_add_node_null_graph(void) {
    assert(graph_add_node(NULL, 1, POSTULATE, "Postulate 1") == 0);
}

static void test_add_node_null_title(void) {
    DependencyGraph graph;
    graph_init(&graph);

    assert(graph_add_node(&graph, 1, POSTULATE, NULL) == 0);
}

static void test_add_node_invalid_id(void) {
    DependencyGraph graph;
    graph_init(&graph);

    assert(graph_add_node(&graph, 0, POSTULATE, "Invalid") == 0);
    assert(graph_add_node(&graph, -1, POSTULATE, "Invalid") == 0);
}

static void test_add_node_empty_title(void) {
    DependencyGraph graph;
    graph_init(&graph);

    assert(graph_add_node(&graph, 1, POSTULATE, "") == 0);
}

static void test_add_node_invalid_type(void) {
    DependencyGraph graph;
    graph_init(&graph);

    assert(graph_add_node(&graph, 1, (NodeType)-1, "Invalid") == 0);
    assert(graph_add_node(&graph, 1, (NodeType)99, "Invalid") == 0);
}

static void test_add_node_duplicate(void) {
    DependencyGraph graph = create_test_graph();

    assert(graph_add_node(&graph, 1, POSTULATE, "Duplicate") == 0);
    assert(graph.node_count == 3);
}

static void test_add_node_max_capacity(void) {
    DependencyGraph graph;
    graph_init(&graph);

    for (int i = 1; i <= MAX_NODES; i++) {
        assert(graph_add_node(&graph, i, POSTULATE, "Postulate") == 1);
    }

    assert(graph.node_count == MAX_NODES);
    assert(graph_add_node(&graph, 101, PROPOSITION, "Extra") == 0);
}

static void test_add_node_long_title(void) {
    DependencyGraph graph;
    graph_init(&graph);

    char title[200];
    memset(title, 'A', sizeof(title) - 1);
    title[sizeof(title) - 1] = '\0';

    assert(graph_add_node(&graph, 1, POSTULATE, title) == 1);

    const ProofNode *node = graph_find_node(&graph, 1);

    assert(node != NULL);
    assert(strlen(node->title) == sizeof(node->title) - 1);
    assert(node->title[sizeof(node->title) - 1] == '\0');
}

// ---------- ADD DEPENDENCY ----------

static void test_add_dependency_success(void) {
    DependencyGraph graph = create_test_graph();

    assert(graph_add_dependency(&graph, 101, 1) == 1);
    assert(graph_add_dependency(&graph, 101, 3) == 1);

    const ProofNode *node = graph_find_node(&graph, 101);

    assert(node->dependency_count == 2);
    assert(node->dependencies[0] == 1);
    assert(node->dependencies[1] == 3);
}

static void test_add_dependency_null_graph(void) {
    assert(graph_add_dependency(NULL, 101, 1) == 0);
}

static void test_add_dependency_self(void) {
    DependencyGraph graph = create_test_graph();

    assert(graph_add_dependency(&graph, 101, 101) == 0);
}

static void test_add_dependency_missing_node(void) {
    DependencyGraph graph = create_test_graph();

    assert(graph_add_dependency(&graph, 999, 1) == 0);
}

static void test_add_dependency_missing_dependency(void) {
    DependencyGraph graph = create_test_graph();

    assert(graph_add_dependency(&graph, 101, 999) == 0);
}

static void test_add_dependency_duplicate(void) {
    DependencyGraph graph = create_test_graph();

    assert(graph_add_dependency(&graph, 101, 1) == 1);
    assert(graph_add_dependency(&graph, 101, 1) == 0);

    assert(graph_find_node(&graph, 101)->dependency_count == 1);
}

static void test_add_dependency_direct_cycle(void) {
    DependencyGraph graph = create_test_graph();

    assert(graph_add_dependency(&graph, 101, 1) == 1);
    assert(graph_add_dependency(&graph, 1, 101) == 0);
}

static void test_add_dependency_indirect_cycle(void) {
    DependencyGraph graph = create_test_graph();

    assert(graph_add_dependency(&graph, 101, 3) == 1);
    assert(graph_add_dependency(&graph, 3, 1) == 1);

    // Would create 101 -> 3 -> 1 -> 101
    assert(graph_add_dependency(&graph, 1, 101) == 0);
}

static void test_add_dependency_max_capacity(void) {
    DependencyGraph graph;
    graph_init(&graph);

    assert(graph_add_node(&graph, 101, PROPOSITION, "Proposition") == 1);

    for (int i = 1; i <= MAX_DEPENDENCIES + 1; i++) {
        assert(graph_add_node(&graph, i, POSTULATE, "Postulate") == 1);
    }

    for (int i = 1; i <= MAX_DEPENDENCIES; i++) {
        assert(graph_add_dependency(&graph, 101, i) == 1);
    }

    assert(graph_add_dependency(&graph, 101, MAX_DEPENDENCIES + 1) == 0);
    assert(graph_find_node(&graph, 101)->dependency_count == MAX_DEPENDENCIES);
}

static void test_add_dependency_chain(void) {
    DependencyGraph graph;
    graph_init(&graph);

    for (int i = 1; i <= 5; i++) {
        assert(graph_add_node(&graph, i, PROPOSITION, "Proposition") == 1);
    }

    for (int i = 5; i > 1; i--) {
        assert(graph_add_dependency(&graph, i, i - 1) == 1);
    }

    assert(graph_add_dependency(&graph, 1, 5) == 0);
}
static void test_add_dependency_recursive_no_path(void) {
    DependencyGraph graph;
    graph_init(&graph);

    assert(graph_add_node(&graph, 1, PROPOSITION, "A") == 1);
    assert(graph_add_node(&graph, 2, PROPOSITION, "B") == 1);
    assert(graph_add_node(&graph, 3, PROPOSITION, "C") == 1);
    assert(graph_add_node(&graph, 4, PROPOSITION, "D") == 1);

    assert(graph_add_dependency(&graph, 2, 1) == 1);

    // Checks whether node 3 reaches node 4.
    // Node 3 has no path to node 4.
    assert(graph_add_dependency(&graph, 4, 2) == 1);

    // The recursion follows 2 -> 1 and finds no path to 3.
    assert(graph_add_dependency(&graph, 3, 2) == 1);
}


static void test_dependency_with_invalid_reference(void) {
    DependencyGraph graph;
    graph_init(&graph);

    assert(graph_add_node(&graph, 1, PROPOSITION, "Proposition 1") == 1);
    assert(graph_add_node(&graph, 2, PROPOSITION, "Proposition 2") == 1);
    assert(graph_add_node(&graph, 3, PROPOSITION, "Proposition 3") == 1);

    // Simulate corrupted graph data:
    // Node 2 depends on a node that does not exist.
    graph.nodes[1].dependencies[0] = 999;
    graph.nodes[1].dependency_count = 1;

    // Adding 1 -> 2 triggers a traversal through node 999.
    // The missing node must be handled safely.
    assert(graph_add_dependency(&graph, 1, 2) == 1);

    const ProofNode *node = graph_find_node(&graph, 1);
    assert(node != NULL);
    assert(node->dependency_count == 1);
    assert(node->dependencies[0] == 2);
}

// ---------- RUN ALL TESTS ----------

void run_dependency_graph_tests(void) {
    test_graph_init();
    test_graph_init_null();

    test_find_existing_node();
    test_find_missing_node();
    test_find_null_graph();

    test_add_node_success();
    test_add_node_null_graph();
    test_add_node_null_title();
    test_add_node_invalid_id();
    test_add_node_empty_title();
    test_add_node_invalid_type();
    test_add_node_duplicate();
    test_add_node_max_capacity();
    test_add_node_long_title();

    test_add_dependency_success();
    test_add_dependency_null_graph();
    test_add_dependency_self();
    test_add_dependency_missing_node();
    test_add_dependency_missing_dependency();
    test_add_dependency_duplicate();
    test_add_dependency_direct_cycle();
    test_add_dependency_indirect_cycle();
    test_add_dependency_max_capacity();
    test_add_dependency_chain();

    test_add_dependency_recursive_no_path();
    test_dependency_with_invalid_reference();

    printf("All dependency graph tests passed!\n");
}

#ifdef DEPENDENCY_GRAPH_TEST_MAIN
int main(void) {
    run_dependency_graph_tests();
    return 0;
}
#endif
