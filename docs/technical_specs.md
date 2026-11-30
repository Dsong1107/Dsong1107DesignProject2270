# Technical Specifications — Lifting Log

## Data Structure

A **binary search tree keyed on exercise name**. Each tree node owns a
`std::vector<SetEntry>` holding every set logged for that exercise.

```
struct SetEntry   { std::string date; double weight; int reps; };
struct ExerciseNode {
    std::string name;                 // BST key
    std::vector<SetEntry> sets;       // all sets for this exercise
    ExerciseNode* left;
    ExerciseNode* right;
};
```

### Why this structure

The application's primary operation is "find one exercise by name," which a BST does in
O(log n) average time against O(n) for a flat vector. The secondary operation is
"display everything alphabetically," which an in-order traversal gives for free — a hash
map would match the lookup speed but would require a separate sort for every display.

Within a node the sets are append-mostly and are always read in full (best set, volume,
and 1RM estimate each scan every set), so there is nothing to gain from a second search
structure at that level. A vector is the right choice there.

**Known tradeoff:** the tree is unbalanced. Loading an alphabetically sorted CSV would
degenerate it into a linked list and make lookup O(n). The supplied data is in
chronological order, which interleaves the exercise names and keeps the tree reasonably
shaped. Balancing was deliberately left out of scope.

### Expected time complexity

| Operation | Complexity | Note |
|---|---|---|
| `findExercise` | O(log n) avg, O(n) worst | n = number of distinct exercises |
| `addExercise` | O(log n) avg, O(n) worst | |
| `addSet` | O(log n) + O(1) amortized | find the node, then append |
| `deleteSet` | O(log n) + O(m) | m = sets for that exercise |
| `bestSet`, `totalVolume`, `estimateOneRepMax` | O(log n) + O(m) | one scan of that exercise's sets |
| `displayAll` | O(n + total sets) | in-order traversal |
| `loadFromCSV` | O(r log n) | r = rows in the file |

## Language and Tooling

- **C++11**, compiled with `-Wall`.
- **GoogleTest** for all automated tests, built via CMake.
- Build: `cmake .. && make` in `build/`, producing `run_tests` and `run_app`.

## Clean Code Rules Applied

1. **Single purpose per function.** Each public method answers one question or performs
   one mutation. Recursive tree walking lives in private helpers.
2. **Functions under 10 lines**, most under 6. Any function that would grow past that is
   split into a helper.
3. **One aspect per test.** Each `TEST` exercises a single behavior — "finds an existing
   exercise" and "returns null for a missing exercise" are separate tests, not two
   assertions in one.
4. **Computation separated from presentation.** Query methods return values and print
   nothing; `displayAll` takes a `std::ostream&`. This means tests assert on returned
   values or on a `std::stringstream`, and never have to capture stdout.
5. **Success reported by return value**, not by printed text, so the behavior under test
   is observable without parsing output.
