# Euclid's Elements

![Language](https://img.shields.io/badge/Language-C-00599C)
![Graphics](https://img.shields.io/badge/Graphics-raylib-blue)
![Build](https://img.shields.io/badge/Build-Makefile-green)
![Assignment](https://img.shields.io/badge/Assignment-1-purple)

An interactive C application for exploring Euclid's *Elements* through geometric constructions, animated proofs and a visual dependency graph.

**Author:** Cristiana Onu  
**Course:** Problem Solving Methods — Assignment 1  
**University:** Babeș-Bolyai University, Faculty of Mathematics and Computer Science

## Table of Contents

- [Overview](#overview)
- [Application Preview](#application-preview)
- [Features](#features)
- [Project Structure](#project-structure)
- [Installation and Running](#installation-and-running)
- [User Guide](#user-guide)
- [Proposition I.1](#proposition-i1)
- [Dependency Graph](#dependency-graph)
- [Testing](#testing)
- [Development Stages](#development-stages)

## Overview

Euclid's *Elements* is built around definitions, postulates and propositions that depend on previously established geometric ideas.

This project makes that approach easier to explore visually. Its current implementation focuses on Book I, Proposition 1: the construction of an equilateral triangle on a given straight line. The proof is displayed step by step, together with the relevant postulates and their dependencies.

## Application Preview

![Euclid's Elements — Proposition I.1](docs/proposition1.png)

*The running application at Step 0 of Proposition I.1, with the initial segment AB and the dependency graph linking Postulates 1 and 3 to the proposition.*

## Features

- Geometry library for points, distances, circles and circle intersections.
- Construction and validation of an equilateral triangle.
- Interactive, step-by-step visualization of Proposition I.1.
- Manual navigation, automatic playback and reset.
- Selectable dependency graph with postulate illustrations.
- Graph validation, including duplicate dependencies and circular dependencies.
- Separation between geometry, proof logic, animation and graphical interface.
- Unit tests for geometry, proof construction, animation and graph operations.

## Project Structure

```text
Euclid_Elements/
├── domain/
│   ├── geometry.c / geometry.h
│   └── dependency_graph.c / dependency_graph.h
├── services/
│   ├── proof_engine.c / proof_engine.h
│   └── proof_animation.c / proof_animation.h
├── ui/
│   ├── proof_view.c / proof_view.h
│   └── graph_view.c / graph_view.h
├── tests/
│   ├── test_geometry.c
│   ├── test_proof_engine.c
│   ├── test_proof_view.c
│   └── test_dependency_graph.c
├── docs/
│   └── proposition1.png
├── main.c
├── README.md
└── Makefile
```

| Layer | Responsibility |
| --- | --- |
| Domain | Geometric objects, mathematical operations and graph data structures |
| Services | Triangle construction, proof steps and animation state |
| UI | Rendering the proof and handling keyboard or mouse input |
| Tests | Validation of the mathematical and application logic |

## Installation and Running

### Requirements

- Clang or a compatible C11 compiler
- raylib
- pkg-config
- Make
- Xcode Command Line Tools on macOS

If the Xcode Command Line Tools are not installed, run:

```bash
xcode-select --install
```

Install the dependencies on macOS with Homebrew:

```bash
brew install raylib pkg-config
```

### Clone the repository

```bash
git clone https://github.com/onucristiana/Euclid_Elements.git
cd Euclid_Elements
```

### Build the graphical application

Open the project folder in VS Code and select **Terminal > New Terminal**, or navigate to the project root using macOS Terminal.

The project includes a Makefile, so all source files and raylib dependencies are handled by the build command.

```bash
make
./euclid
```

The first command compiles the program and creates the executable `euclid`. The second starts the graphical application.

Alternatively, build and launch the application with one command:

```bash
make run
```

To remove the old executable and rebuild the project:

```bash
make clean
make
./euclid
```

## User Guide

The application window is divided into two panels:

- **Dependency graph:** the left panel shows Postulate 1, Postulate 3 and Proposition I.1 as connected nodes. Click a node to open its content.
- **Proof visualization:** the right panel displays the selected postulate or the geometric construction of Proposition I.1.
- **Step counter:** shows the current construction step, from 0 to 4.
- **Keyboard instructions:** the bottom of the proof panel lists the keys used to navigate and play the animation.

### Interactive Controls

Select **Proposition I.1** in the dependency graph to use the keyboard controls.

| Input | Action |
| --- | --- |
| Right arrow | Advance to the next proof step |
| Left arrow | Return to the previous proof step |
| Space | Play or pause automatic animation |
| R | Reset the proof to Step 0 |
| Mouse click on a node | Display a postulate or proposition |

#### Right Arrow — Next

Moves forward by one step, revealing the next part of the geometric construction. The final state is Step 4, where the equilateral triangle is complete. Manual navigation stops automatic playback.

#### Left Arrow — Previous

Moves backward by one step, hiding the most recently added part of the construction. Step 0 is the earliest state. Like the right arrow, this control stops automatic playback.

#### Space — Play / Pause

Starts automatic playback through the construction, advancing one step every two seconds. Press Space again to pause at the current stage. Playback stops at Step 4; pressing Space at the final step restarts the proof from Step 0.

#### R — Reset

Returns the proof to Step 0, where only segment AB is displayed, and stops automatic playback.

#### Mouse — Dependency Graph

- **Postulate 1:** displays a straight-line illustration and explains that a straight line can be drawn between any two points.
- **Postulate 3:** displays a circle with a center and radius and explains that a circle can be drawn with any center and radius.
- **Proposition I.1:** opens the interactive equilateral-triangle construction.

The connecting lines indicate which postulates are used by the proposition. Keyboard animation controls apply when Proposition I.1 is selected.

### Suggested Walkthrough

1. Click Postulate 1 to understand how the initial segment is constructed.
2. Click Postulate 3 to examine the circle construction.
3. Select Proposition I.1 and press **R** to return to the start.
4. Press the right arrow repeatedly to follow each construction step.
5. Press **R**, then **Space** to watch the construction automatically.
6. Use the left arrow to revisit earlier stages and compare the geometric elements.

Close the application window to exit the program.

## Proposition I.1

**Problem:** Construct an equilateral triangle on a given finite straight line.

| Step | Construction |
| --- | --- |
| 0 | Draw the segment AB. |
| 1 | Draw a circle centered at A with radius AB. |
| 2 | Draw a second circle centered at B with the same radius. |
| 3 | Identify one of the intersection points, C. |
| 4 | Draw AC and BC to complete triangle ABC. |

Since C lies on the first circle, AC = AB. Since C also lies on the second circle, BC = AB. Therefore, all three sides are equal and ABC is an equilateral triangle.

The proof engine calculates the circle intersection and constructs the triangle. A separate validation function checks the side lengths with a numerical tolerance.

## Dependency Graph

The graph displays the relationship between Euclid's postulates and propositions. The user can select the nodes to view their content.

```mermaid
flowchart TD
    P1["Postulate 1: Straight line"] --> I1["Proposition I.1: Equilateral triangle"]
    P3["Postulate 3: Circle"] --> I1
```

- **Postulate 1:** A straight line can be drawn from any point to any point.
- **Postulate 3:** A circle can be drawn with any center and any radius.
- **Proposition I.1:** Uses the two postulates to construct an equilateral triangle.

The domain graph supports postulates, common notions and propositions. It validates node IDs, dependencies and prevents cycles. The current graphical view contains the three nodes shown above; the complete book is not yet implemented.

## Testing

All four non-graphical test suites passed when checked from the project source. They can be compiled independently, without raylib.

### Geometry tests

```bash
clang -std=c11 -Wall -Wextra \
  tests/test_geometry.c domain/geometry.c -lm -o test_geometry
./test_geometry
```

### Proof engine tests

```bash
clang -std=c11 -Wall -Wextra \
  tests/test_proof_engine.c domain/geometry.c \
  services/proof_engine.c -lm -o test_proof_engine
./test_proof_engine
```

### Proof animation tests

```bash
clang -std=c11 -Wall -Wextra -DPROOF_VIEW_TEST_MAIN \
  tests/test_proof_view.c domain/geometry.c \
  services/proof_engine.c services/proof_animation.c \
  -lm -o proof_view_tests
./proof_view_tests
```

### Dependency graph tests

```bash
clang -std=c11 -Wall -Wextra -DDEPENDENCY_GRAPH_TEST_MAIN \
  tests/test_dependency_graph.c domain/dependency_graph.c \
  -o test_dependency_graph
./test_dependency_graph
```

| Test suite | Main checks |
| --- | --- |
| Geometry | Point validity, distances and circle intersections |
| Proof engine | Valid and invalid triangle construction and equality of sides |
| Proof animation | Navigation, playback, reset and timing edge cases |
| Dependency graph | Node creation, lookup, dependency validation and cycle detection |

### Code Coverage

Example: measure coverage for the proof animation module using Clang on macOS.

```bash
clang -std=c11 -g -O0 -fprofile-instr-generate -fcoverage-mapping \
  -DPROOF_VIEW_TEST_MAIN tests/test_proof_view.c \
  domain/geometry.c services/proof_engine.c services/proof_animation.c \
  -lm -o proof_animation_coverage

LLVM_PROFILE_FILE=proof_animation.profraw ./proof_animation_coverage
xcrun llvm-profdata merge -sparse proof_animation.profraw \
  -o proof_animation.profdata
xcrun llvm-cov report ./proof_animation_coverage \
  -instr-profile=proof_animation.profdata services/proof_animation.c
```

## Development Stages

1. Geometry domain and mathematical operations.
2. Implementation of Proposition I.1 in the proof engine.
3. Proof animation and raylib visualization.
4. Dependency graph and interactive node selection.
5. Unit testing and code coverage.

---

Developed as part of the Problem Solving Methods course.
