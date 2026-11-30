# Selected Chat History

Selected prompts and responses from the design conversation, before any code was
written. Claude's replies are abridged where marked with an ellipsis; my own
prompts are verbatim.

---

**Me:**

> lets make a logging app for lifters that tracks their sets, calculates their
> one rep maxes, and total volume. Simple tool for lifters to track their
> progress, it can be ran on command line and should take input data from a csv.
> what kind of data structure do you think would be the best for optimization?
> no need to do anything now, lets just do the design process. This should be
> written preferably in cpp for my comprehension, and I was thinking about using
> a vector or a bst

**Claude:** *Recommendation: a `std::vector` as the main store, plus a hash map index.*

> Go with the vector. A hand-written BST would hurt you here, and the reason is
> specific to this data.
>
> **Why not a BST.** Your input arrives already sorted. A training log CSV is in
> date order. If you insert sorted keys into a plain hand-written BST, every node
> becomes the right child of the one before it. The tree turns into a linked
> list, and every operation becomes O(n), not O(log n). To avoid that you'd need
> a self-balancing tree...
>
> **Cache locality.** A vector keeps its elements next to each other in memory,
> so scanning it is very fast. Tree nodes are scattered across the heap, and
> following each pointer can miss the cache. Most of your work is scanning
> everything ("total volume", "best e1RM"), and that's exactly where vectors win.

It proposed one flat `std::vector<Set>` as the single source of truth, with an
`unordered_map<std::string, ExerciseStats>` holding precomputed per-exercise
totals and indices pointing back into that vector.

**Me:**

> no, I think a bst keyed by exercise name would be faster than just a vector,
> each tree node should have a vector holding every set logged for that exercise

**Claude:**

> That design works. What I argued against earlier was a BST keyed by **date**.
> Your version is keyed by **exercise name**, so most of my objections don't
> apply.
>
> - **The tree stays small.** A lifter does maybe 20-50 distinct exercises. A
>   balanced tree is about 5-6 levels deep, and even a lopsided one is only a
>   few dozen nodes, so the risk of the tree degenerating into a list doesn't
>   matter much.
> - **No sorted-insert problem.** New names show up in the order you first log
>   each exercise, which isn't alphabetical. A plain hand-written BST will stay
>   reasonably balanced.
> - **Each exercise's sets sit together in memory.** Scanning one lift's history
>   reads one vector straight through, with no jumping around. That's actually
>   better than my version, where the map stored indices pointing back into one
>   big shared vector.
> - **The BST gives you alphabetical order.** An in-order traversal prints the
>   summary sorted by name.

---

The implemented `LiftTree` is this design: a binary search tree keyed on
exercise name, each node owning a `std::vector<SetEntry>` of that exercise's
sets. The supplied CSV is in chronological order, so the nine exercises enter
the tree in first-appearance order rather than alphabetically and the tree
reaches a depth of 4.
