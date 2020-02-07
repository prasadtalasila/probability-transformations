#include <gtest/gtest.h>

#include "deduplication/classic/binomial.cpp"
#include "deduplication/classic/cd_deduplication.cpp"
#include "deduplication/classic/geom.cpp"
#include "deduplication/classic/poisson.cpp"
#include "deduplication/classic/uniform.cpp"

#include "deduplication/gr/binomial.cpp"
#include "deduplication/gr/gd_deduplication.cpp"
#include "deduplication/gr/geom.cpp"
#include "deduplication/gr/poisson.cpp"
#include "deduplication/gr/uniform.cpp"

#include "gen_size/classic/gs_classic.hpp"
#include "logger.cpp"
#include "parameters.cpp"

TEST(dummy, to_produce_test_coverage_report) {
  ASSERT_TRUE(true);
}
