# Deferred R5 byte-offset view clusters

Clusters checked during R5 typing batches that should be skipped by routine `views_census.py` sweeps until a targeted codegen/policy change applies. Pass `--skip state/r5_deferred.md` to `tools/consolidate/views_census.py`.

| Cluster | Views | Reason |
|---|---:|---|
| `src/rel/movie_module/mpv_mcy.c:MPVMC_Copy16x16Full` | 13 | Unaligned big-endian byte-stream reads (`p + 2`, `p - 1`, `p - 3`) for MPEG-2 motion compensation, not struct views. |
