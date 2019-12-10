#!/bin/bash
mkdir -p experiments/logs/nohup
nohup ./build/experiments/deduplication/classic/binomial/binomialDedup >experiments/logs/nohup/binomialDedup.out 2>&1 &
nohup ./build/experiments/deduplication/classic/geom/geomDedup >experiments/logs/nohup/geomDedup.out 2>&1 &
nohup ./build/experiments/deduplication/classic/poisson/poissonDedup >experiments/logs/nohup/poissonDedup.out 2>&1 &
nohup ./build/experiments/deduplication/classic/uniform/uniformDedup >experiments/logs/nohup/uniformDedup.out 2>&1 &
nohup ./build/experiments/deduplication/gr/binomial/binomial_GR_Dedup >experiments/logs/nohup/binomial_GR.out 2>&1 &
nohup ./build/experiments/deduplication/gr/geom/geom_GR_Dedup >experiments/logs/nohup/geom_GR.out 2>&1 &
nohup ./build/experiments/deduplication/gr/poisson/poisson_GR_Dedup >experiments/logs/nohup/poisson_GR.out 2>&1 &
nohup ./build/experiments/deduplication/gr/uniform/uniform_GR_Dedup >experiments/logs/nohup/uniform_GR.out 2>&1 &
