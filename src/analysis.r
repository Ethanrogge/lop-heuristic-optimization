library(dplyr)

# Charger les données
data <- read.csv("raw.csv", stringsAsFactors = FALSE)

# Identifiant unique d'algorithme
data$algo_id <- paste(data$start, data$algo, data$neighborhood, data$pivot, sep="|")

# =========================
# EXERCISE 1.1 : 12 LS
# =========================

ls_data <- subset(data, algo == "LS")

summary_ls <- ls_data %>%
  group_by(algo_id) %>%
  summarise(
    avg_dev = mean(deviation, na.rm = TRUE),
    sd_dev = sd(deviation, na.rm = TRUE),
    total_time = sum(time, na.rm = TRUE),
    n = n()
  ) %>%
  arrange(avg_dev)

cat("===== EXERCISE 1.1 SUMMARY =====\n")
print(summary_ls)

write.csv(summary_ls, "summary_ls.csv", row.names = FALSE)

# Pairwise Wilcoxon tests for LS
algos_ls <- unique(ls_data$algo_id)
wilcox_ls <- data.frame()

for (i in 1:(length(algos_ls)-1)) {
  for (j in (i+1):length(algos_ls)) {
    a1 <- algos_ls[i]
    a2 <- algos_ls[j]

    d1 <- subset(ls_data, algo_id == a1)[order(subset(ls_data, algo_id == a1)$instance), ]
    d2 <- subset(ls_data, algo_id == a2)[order(subset(ls_data, algo_id == a2)$instance), ]

    # sécurité : garder seulement les mêmes instances
    common_instances <- intersect(d1$instance, d2$instance)
    d1 <- d1[d1$instance %in% common_instances, ]
    d2 <- d2[d2$instance %in% common_instances, ]

    d1 <- d1[order(d1$instance), ]
    d2 <- d2[order(d2$instance), ]

    test <- wilcox.test(d1$deviation, d2$deviation, paired = TRUE)

    wilcox_ls <- rbind(wilcox_ls, data.frame(
      algo1 = a1,
      algo2 = a2,
      p_value = test$p.value
    ))
  }
}

cat("\n===== EXERCISE 1.1 WILCOXON =====\n")
print(wilcox_ls)

write.csv(wilcox_ls, "wilcoxon_ls.csv", row.names = FALSE)

# =========================
# EXERCISE 1.2 : VND
# =========================

vnd_data <- subset(data, algo == "VND1" | algo == "VND2")

summary_vnd <- vnd_data %>%
  group_by(algo_id) %>%
  summarise(
    avg_dev = mean(deviation, na.rm = TRUE),
    sd_dev = sd(deviation, na.rm = TRUE),
    total_time = sum(time, na.rm = TRUE),
    n = n()
  ) %>%
  arrange(avg_dev)

cat("\n===== EXERCISE 1.2 SUMMARY =====\n")
print(summary_vnd)

write.csv(summary_vnd, "summary_vnd.csv", row.names = FALSE)

v1 <- subset(vnd_data, algo == "VND1")
v2 <- subset(vnd_data, algo == "VND2")

common_instances <- intersect(v1$instance, v2$instance)
v1 <- v1[v1$instance %in% common_instances, ]
v2 <- v2[v2$instance %in% common_instances, ]

v1 <- v1[order(v1$instance), ]
v2 <- v2[order(v2$instance), ]

wilcox_vnd <- wilcox.test(v1$deviation, v2$deviation, paired = TRUE)

cat("\n===== EXERCISE 1.2 WILCOXON =====\n")
print(wilcox_vnd)

write.csv(
  data.frame(
    algo1 = "cw|VND1|-|-",
    algo2 = "cw|VND2|-|-",
    p_value = wilcox_vnd$p.value
  ),
  "wilcoxon_vnd.csv",
  row.names = FALSE
)
