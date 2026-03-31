XLA_FLAGS="--xla_dump_to=./graphs --xla_dump_hlo_as_dot" iex -S mix
dot -Tsvg graphs/module_0001.main.before_optimizations.dot -o graph-1.svg
dot -Tsvg graphs/module_0001.main.cpu_after_optimizations.dot -o graph-2.svg