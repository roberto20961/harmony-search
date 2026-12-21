#!/bin/bash
# Downloads the CEC2017 benchmark (code and data), which is not included in this repository.
set -e
cd "$(dirname "$0")"
[ -d benchmark ] || git clone https://github.com/dmolina/cec2017real.git benchmark
git -C benchmark checkout --quiet b45e2233073a2cb451296706be3740aa9cbe6bfe
ln -sfn benchmark/code/input_data input_data   # the benchmark reads its data from ./input_data
