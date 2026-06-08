# =============================================================================
# test-anova.R — R cross-validation for anova category (ANOVA) (2 endpoints)
# =============================================================================

library(testthat)

# --- One-way ANOVA ------------------------------------------------------------

test_that("anova/oneway: 3 groups", {
  resp <- post_api("/api/anova/oneway", list(groups = groups_3))

  all_data <- c(group1, group2, group3)
  all_group <- factor(rep(1:3, each = 20))
  r <- anova(lm(all_data ~ all_group))

  # Between groups
  expect_equal(resp$result$between$ss, r$`Sum Sq`[1], tolerance = TOL_STATISTIC)
  expect_equal(resp$result$between$df, r$Df[1], tolerance = TOL_STATISTIC)
  expect_equal(resp$result$between$ms, r$`Mean Sq`[1], tolerance = TOL_STATISTIC)
  expect_equal(resp$result$between$f_statistic, r$`F value`[1], tolerance = TOL_STATISTIC)
  expect_equal(resp$result$between$p_value, r$`Pr(>F)`[1], tolerance = TOL_PVALUE)

  # Within groups
  expect_equal(resp$result$within$ss, r$`Sum Sq`[2], tolerance = TOL_STATISTIC)
  expect_equal(resp$result$within$df, r$Df[2], tolerance = TOL_STATISTIC)
  expect_equal(resp$result$within$ms, r$`Mean Sq`[2], tolerance = TOL_STATISTIC)

  # Total
  expect_equal(resp$result$ss_total, sum(r$`Sum Sq`), tolerance = TOL_STATISTIC)
  expect_equal(resp$result$n_groups, 3)
  expect_equal(resp$result$n_total, 60)
  expect_equal(resp$result$grand_mean, mean(all_data), tolerance = TOL_BASIC)
})

# --- Tukey HSD (multiple comparisons) ----------------------------------------

test_that("anova/posthoc-tukey: 3 groups", {
  resp <- post_api("/api/anova/posthoc-tukey", list(
    groups = groups_3,
    options = list(alpha = 0.05)
  ))

  all_data <- c(group1, group2, group3)
  all_group <- factor(rep(1:3, each = 20))
  r_aov <- aov(all_data ~ all_group)
  r_tukey <- TukeyHSD(r_aov, conf.level = 0.95)
  tukey_df <- as.data.frame(r_tukey$all_group)

  expect_equal(length(resp$result$comparisons), nrow(tukey_df))

  # statcpp is 0-indexed and (group_i - group_j) direction may be opposite to R
  # Compare using absolute values; p-values are direction-independent so compare directly
  for (i in seq_len(nrow(tukey_df))) {
    comp <- resp$result$comparisons[[i]]
    # Absolute value of mean_diff should match
    expect_equal(abs(comp$mean_diff), abs(tukey_df$diff[i]), tolerance = TOL_STATISTIC)
    # p-value is independent of sign
    expect_equal(comp$p_value, tukey_df$`p adj`[i], tolerance = TOL_PVALUE)
    # Confidence interval width should match
    # Using TOL_PVALUE due to approximation accuracy differences in the Studentized Range distribution
    api_width <- comp$upper - comp$lower
    r_width <- tukey_df$upr[i] - tukey_df$lwr[i]
    expect_equal(api_width, r_width, tolerance = TOL_PVALUE)
  }
})
