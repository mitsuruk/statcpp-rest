# =============================================================================
# test-reg.R — R cross-validation for reg category (regression analysis) (5 endpoints)
# =============================================================================

library(testthat)

# --- Simple regression --------------------------------------------------------

test_that("reg/simple: basic test", {
  resp <- post_api("/api/reg/simple", list(data1 = reg_x, data2 = reg_y))
  r <- lm(reg_y ~ reg_x)
  r_s <- summary(r)

  expect_equal(resp$result$intercept, unname(coef(r)[1]), tolerance = TOL_STATISTIC)
  expect_equal(resp$result$slope, unname(coef(r)[2]), tolerance = TOL_STATISTIC)
  expect_equal(resp$result$r_squared, r_s$r.squared, tolerance = TOL_STATISTIC)
  expect_equal(resp$result$adj_r_squared, r_s$adj.r.squared, tolerance = TOL_STATISTIC)
  expect_equal(resp$result$residual_se, r_s$sigma, tolerance = TOL_STATISTIC)

  # F-statistic
  f_stat <- unname(r_s$fstatistic[1])
  expect_equal(resp$result$f_statistic, f_stat, tolerance = TOL_STATISTIC)

  # Standard errors of coefficients
  expect_equal(resp$result$intercept_se, r_s$coefficients[1, 2], tolerance = TOL_STATISTIC)
  expect_equal(resp$result$slope_se, r_s$coefficients[2, 2], tolerance = TOL_STATISTIC)

  # t-statistics of coefficients
  expect_equal(resp$result$intercept_t, r_s$coefficients[1, 3], tolerance = TOL_STATISTIC)
  expect_equal(resp$result$slope_t, r_s$coefficients[2, 3], tolerance = TOL_STATISTIC)

  # p-values of coefficients
  expect_equal(resp$result$intercept_p, r_s$coefficients[1, 4], tolerance = TOL_PVALUE)
  expect_equal(resp$result$slope_p, r_s$coefficients[2, 4], tolerance = TOL_PVALUE)
})

# --- Multiple regression ------------------------------------------------------

test_that("reg/multiple: basic test", {
  # X_mat is a 20x3 matrix, y_vec is a vector of length 20
  # Send to API as a list of rows
  X_list <- lapply(1:nrow(X_mat), function(i) as.numeric(X_mat[i, ]))
  resp <- post_api("/api/reg/multiple", list(X = X_list, y = y_vec))

  r <- lm(y_vec ~ X_mat)
  r_s <- summary(r)

  # Coefficients (intercept + 3 slopes)
  expected_coefs <- unname(coef(r))
  resp_coefs <- unlist(resp$result$coefficients)
  expect_equal(resp_coefs, expected_coefs, tolerance = TOL_STATISTIC)

  # R^2, adj R^2
  expect_equal(resp$result$r_squared, r_s$r.squared, tolerance = TOL_STATISTIC)
  expect_equal(resp$result$adj_r_squared, r_s$adj.r.squared, tolerance = TOL_STATISTIC)

  # F-statistic
  expect_equal(resp$result$f_statistic, unname(r_s$fstatistic[1]), tolerance = TOL_STATISTIC)
})

# --- Prediction (simple regression) -------------------------------------------

test_that("reg/predict: simple regression, point prediction + intervals", {
  x_new <- 15
  resp <- post_api("/api/reg/predict", list(
    data1 = reg_x, data2 = reg_y,
    x_new = x_new,
    options = list(confidence = 0.95, interval = TRUE)
  ))

  r <- lm(reg_y ~ reg_x)
  pred_pi <- predict(r, newdata = data.frame(reg_x = x_new),
                     interval = "prediction", level = 0.95)
  pred_ci <- predict(r, newdata = data.frame(reg_x = x_new),
                     interval = "confidence", level = 0.95)

  expect_equal(resp$result$prediction, pred_pi[1, "fit"], tolerance = TOL_STATISTIC)
  expect_equal(resp$result$prediction_interval$lower, pred_pi[1, "lwr"],
               tolerance = TOL_CI)
  expect_equal(resp$result$prediction_interval$upper, pred_pi[1, "upr"],
               tolerance = TOL_CI)
  expect_equal(resp$result$confidence_interval_mean$lower, pred_ci[1, "lwr"],
               tolerance = TOL_CI)
  expect_equal(resp$result$confidence_interval_mean$upper, pred_ci[1, "upr"],
               tolerance = TOL_CI)
})

# --- Residual diagnostics (simple regression) ---------------------------------

test_that("reg/residuals: simple regression", {
  resp <- post_api("/api/reg/residuals", list(data1 = reg_x, data2 = reg_y))
  r <- lm(reg_y ~ reg_x)

  # Residuals
  expect_equal(unlist(resp$result$residuals), unname(residuals(r)),
               tolerance = TOL_STATISTIC)

  # Standardized residuals: statcpp computes e_i / s (s = residual SE)
  s <- summary(r)$sigma
  expected_std <- unname(residuals(r)) / s
  expect_equal(unlist(resp$result$standardized_residuals),
               expected_std, tolerance = TOL_STATISTIC)

  # Studentized residuals: statcpp corresponds to R's rstandard() (internally studentized)
  expect_equal(unlist(resp$result$studentized_residuals),
               unname(rstandard(r)), tolerance = TOL_STATISTIC)

  # Hat values
  expect_equal(unlist(resp$result$hat_values),
               unname(hatvalues(r)), tolerance = TOL_STATISTIC)

  # Cook's distance: statcpp computes (e_i/s)^2 * h_ii / (p * (1 - h_ii))
  p <- length(coef(r))  # Number of parameters (intercept + slopes)
  h <- unname(hatvalues(r))
  expected_cooks <- expected_std^2 * h / (p * (1 - h))
  expect_equal(unlist(resp$result$cooks_distance),
               expected_cooks, tolerance = TOL_STATISTIC)

  # Durbin-Watson statistic (manual calculation)
  res <- residuals(r)
  dw <- sum(diff(res)^2) / sum(res^2)
  expect_equal(resp$result$durbin_watson, dw, tolerance = TOL_STATISTIC)
})

# --- VIF (multiple regression) ------------------------------------------------

test_that("reg/vif: 3 variables", {
  X_list <- lapply(1:nrow(X_mat), function(i) as.numeric(X_mat[i, ]))
  resp <- post_api("/api/reg/vif", list(X = X_list))

  # Manual calculation: regress each column on the others to get R^2, VIF = 1/(1-R^2)
  expected_vif <- numeric(ncol(X_mat))
  for (k in 1:ncol(X_mat)) {
    r <- lm(X_mat[, k] ~ X_mat[, -k])
    expected_vif[k] <- 1 / (1 - summary(r)$r.squared)
  }
  expect_equal(unlist(resp$result$vif), expected_vif, tolerance = TOL_STATISTIC)
})
