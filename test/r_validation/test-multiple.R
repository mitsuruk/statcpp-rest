# =============================================================================
# test-multiple.R — R cross-validation for multiple category (multiple testing correction) (3 endpoints)
# =============================================================================

library(testthat)

# Test p-values
pvals <- c(0.01, 0.04, 0.03, 0.005, 0.15, 0.001)

# --- Bonferroni correction ----------------------------------------------------

test_that("multiple/bonferroni: basic test", {
  resp <- post_api("/api/multiple/bonferroni", list(p_values = pvals))
  expected <- p.adjust(pvals, method = "bonferroni")
  expect_equal(unlist(resp$result$corrected), expected, tolerance = TOL_PVALUE)
  expect_equal(unlist(resp$result$original), pvals, tolerance = TOL_PVALUE)
})

test_that("multiple/bonferroni: clipped at 1.0", {
  # Case where large p-value * n exceeds 1.0
  large_pvals <- c(0.3, 0.5, 0.8)
  resp <- post_api("/api/multiple/bonferroni", list(p_values = large_pvals))
  expected <- p.adjust(large_pvals, method = "bonferroni")
  expect_equal(unlist(resp$result$corrected), expected, tolerance = TOL_PVALUE)
  # All values should be <= 1.0
  for (val in resp$result$corrected) {
    expect_true(val <= 1.0)
  }
})

# --- Holm correction ----------------------------------------------------------

test_that("multiple/holm: basic test", {
  resp <- post_api("/api/multiple/holm", list(p_values = pvals))
  expected <- p.adjust(pvals, method = "holm")
  expect_equal(unlist(resp$result$corrected), expected, tolerance = TOL_PVALUE)
})

# --- Benjamini-Hochberg correction --------------------------------------------

test_that("multiple/bh: basic test", {
  resp <- post_api("/api/multiple/bh", list(p_values = pvals))
  expected <- p.adjust(pvals, method = "BH")
  expect_equal(unlist(resp$result$corrected), expected, tolerance = TOL_PVALUE)
})
