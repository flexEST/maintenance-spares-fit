# Maintenance Spares Fit

Choose which preventive-maintenance jobs fit the parts on hand. A job is
either fully supplied or deferred; a kit is never reserved in part.
Runs offline on a text inventory, with no integrations or writes.

```sh
c++ -std=c++17 -O2 -Wall -Wextra fit.cpp -o maintenance-spares-fit
./maintenance-spares-fit examples/workshop.txt
sh test.sh
```

In the demo, choosing the single highest-priority job would spend both belts
on a priority-9 compressor. The exact plan instead reserves parts for two
priority-6 jobs. The pump cannot be supplied even before any allocation.
Exit 1 is expected because two jobs are deferred.

## Format

- `stock PART QUANTITY`: existing count, which may be zero.
- `job JOB PRIORITY PART=QUANTITY ...`: positive priority and one or more
  distinct required parts, each with a positive quantity.
- Empty lines and lines whose first token starts with `#` are ignored.
  IDs are 1–40 ASCII letters, digits, underscores, or hyphens. Job IDs and
  part IDs must be unique within their types; all referenced parts must
  be explicitly declared. Numbers are at most 1,000,000.

The solver enumerates feasible subsets using branch-and-bound, with an
upper bound equal to the sum of remaining priorities. It maximizes total
priority, then selected job count, then takes the lexicographically first
sorted list of selected IDs. Input is bounded at 20 jobs and 20 parts;
runtime is exponential in the worst case. This models parts only, not
staffing, deadlines, substitution, or maintenance safety judgments.

Deferred rows show the missing quantities given the suggested allocation,
including whether the original inventory could ever have supplied the job
by itself. Exit 0 means every job fits, 1 means a valid plan with deferrals,
and 2 means invalid input or usage.

MIT licensed.
