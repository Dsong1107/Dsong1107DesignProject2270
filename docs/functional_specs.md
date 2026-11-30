# Functional Specifications — Lifting Log

## Goals

Build a command-line application that stores a strength-training log read from a CSV
file, and lets a lifter look up any exercise to see its full set history, its best
set, its estimated one-rep max, and its total training volume.

## Learning Objective

I want to learn how committing to a data structure early decides which operations
stay cheap later, and how to check AI-generated code against my own specification
instead of trusting the explanation that comes with it.

## List of Features

### Entering data

| Feature | How the user interacts |
|---|---|
| Bulk load | On startup the program reads `data/lifting_log.csv` and builds the log. One CSV row is one logged set. |
| Add a set | Menu option; the program prompts for exercise name, date, weight, and reps. |
| Add an exercise | Implied by adding a set for an exercise not yet in the log. |

### Retrieving data

| Feature | What the user gets back |
|---|---|
| Display full log | Every exercise in alphabetical order, each with all of its logged sets. |
| Look up one exercise | Every set logged for that exercise, in the order recorded. |
| Best set | The heaviest set logged for an exercise (ties broken by more reps). |
| Estimated one-rep max | The highest Epley estimate across all sets for that exercise. |
| Total volume | Sum of weight x reps across all sets for that exercise. |

### Modifying data

| Feature | How the user interacts |
|---|---|
| Delete a set | Menu option; the program prompts for exercise name and date, and removes that set. |

## Boundary Condition Behaviors

| Situation | Behavior |
|---|---|
| Exercise does not exist | Report "exercise not found" and return without changing the log. |
| Duplicate exercise added | The existing exercise is kept; no second node is created. |
| Empty log | Display reports that no exercises are logged; computations report no data rather than dividing by zero. |
| Invalid input | Weight must be greater than 0 and reps must be at least 1; rows or entries failing this are rejected. |
| Malformed CSV row | Rows without exactly four fields, or with non-numeric weight or reps, are skipped. The rest of the file still loads. |
| Deleting a set that is not there | Report "set not found"; the exercise node remains, including when its set list becomes empty. |
