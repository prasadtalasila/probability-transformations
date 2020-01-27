# script to plot generation size for a range of 
# (n,p) parameters of binomial distribution
# transformations - classical, GD with GR 1-byte deviation

# input column conventions
# columns: dedup_type,execution_mode,distribution,n,p,generation_size
# dedup_type - CD, GD with GR
# execution_mode - sequential or concurrent
# distribution - binomial distribution
# N - n parameter of binomial distribution (n,p)
# p - p parameter of binomial distribution (n,p)
# generation_size - number of input blocks required to achieve
#  a compression gain of 100.

library(methods)
library(dplyr, warn.conflicts = FALSE)
library(ggplot2)
library(scales)

df <- read.csv(file = "data/gen_size/binomial.csv", 
               header = TRUE, sep = ",")

########################
# Range plot for p vs generation size

# create ribbon for classic deduplication
df_cd <- df %>% filter(dedup_type == "CD") %>% select(p, generation_size) 
df_cd_min <- summarise(group_by(df_cd, p), min(generation_size)) %>% 
  rename(minN = "min(generation_size)")
df_cd_max <- summarise(group_by(df_cd, p), max(generation_size)) %>% 
  rename(maxN = "max(generation_size)")
df_cd_mean <- summarise(group_by(df_cd, p), mean(generation_size)) %>% 
  rename(meanN = "mean(generation_size)")
df_cd_ribbon <- merge(x = df_cd_min, y = df_cd_max, by = "p", all = TRUE)

# create ribbon for generalized deduplication
df_gd <- df %>% filter(dedup_type == "GD with GR") %>% 
  select(p, generation_size) 
df_gd_min <- summarise(group_by(df_gd, p), min(generation_size)) %>% 
  rename(minN = "min(generation_size)")
df_gd_max <- summarise(group_by(df_gd, p), max(generation_size)) %>% 
  rename(maxN = "max(generation_size)")
df_gd_mean <- summarise(group_by(df_gd, p), mean(generation_size)) %>% 
  rename(meanN = "mean(generation_size)")
df_gd_ribbon <- merge(x = df_gd_min, y = df_gd_max, by = "p", all = TRUE)

gen_plot <- ggplot(df)
gen_plot <- gen_plot + 
  theme_bw(base_size = 12) +
  geom_ribbon(data = df_cd_ribbon, aes(x = p, ymin = minN, 
    ymax = maxN, fill = "CD")) +
  geom_line(data = df_cd_mean, aes(x = p, y = meanN, 
    linetype = "dashed")) +
  geom_ribbon(data = df_gd_ribbon, aes(x = p, ymin = minN, ymax = maxN, 
    fill = "GD with GR")) +
  geom_line(data = df_gd_mean, aes(x = p, y = meanN, 
    linetype = "solid")) +
  scale_x_continuous(name = "Probability (p)", 
    breaks = c(0.1, 0.2, 0.3, 0.4, 0.5, 0.6, 0.7, 0.8, 0.9),
    limits = c(0.1, 0.9)) +
  scale_y_log10(name = "Number of blocks (N)",
    breaks = c(1e2, 1e3, 1e4, 1e5, 1e6, 1e7),
   labels = c(expression(10^2), expression(10^3), expression(10^4),
     expression(10^5), expression(10^6), expression(10^7)), 
     limits = c(1e2, 1e7)) +
  scale_linetype_manual(name = "", values = c("dotted", "solid"), 
    labels = c(expression(meanN['CD']), expression(meanN['GD with GR']))) +
  scale_fill_manual(name = "", values = c("grey90", "grey60")) +
  guides(color = FALSE) +
  theme(legend.position = c(0.5, 0.8), legend.direction = "vertical", 
    legend.box = "horizontal", 
    plot.margin = unit(c(0.1, 0.8, 0.2, 0.2), "cm")) +
  theme(legend.text = element_text(size = 12), 
        legend.key.size = unit(3, "line"), legend.key.height = unit(0.6, "line")) +
  theme(legend.title = element_blank())

ggsave("images/binomial/gen_size_p_ribbon.pdf", plot = gen_plot, 
       width = 6, height = 5, dpi = 300, units = "in", device = 'pdf')

ggsave("images/binomial/gen_size_p_ribbon.png", plot = gen_plot, 
       width = 6, height = 5, dpi = 300, units = "in", device = 'png')




########################
# Range plot for n vs generation size

# create ribbon for classic deduplication
df_cd <- df %>% filter(dedup_type == "CD") %>% select(N, generation_size) 
df_cd_min <- summarise(group_by(df_cd, N), min(generation_size)) %>% 
  rename(minN = "min(generation_size)")
df_cd_max <- summarise(group_by(df_cd, N), max(generation_size)) %>% 
  rename(maxN = "max(generation_size)")
df_cd_mean <- summarise(group_by(df_cd, N), mean(generation_size)) %>% 
  rename(meanN = "mean(generation_size)")
df_cd_ribbon <- merge(x = df_cd_min, y = df_cd_max, by = "N", all = TRUE)

# create ribbon for generalized deduplication
df_gd <- df %>% filter(dedup_type == "GD with GR") %>% 
  select(N, generation_size) 
df_gd_min <- summarise(group_by(df_gd, N), min(generation_size)) %>% 
  rename(minN = "min(generation_size)")
df_gd_max <- summarise(group_by(df_gd, N), max(generation_size)) %>% 
  rename(maxN = "max(generation_size)")
df_gd_mean <- summarise(group_by(df_gd, N), mean(generation_size)) %>% 
  rename(meanN = "mean(generation_size)")
df_gd_ribbon <- merge(x = df_gd_min, y = df_gd_max, by = "N", all = TRUE)

gen_plot <- ggplot(df)
gen_plot <- gen_plot + 
  theme_bw(base_size = 12) +
  geom_ribbon(data = df_cd_ribbon, aes(x = N, ymin = minN, 
    ymax = maxN, fill = "CD")) +
  geom_line(data = df_cd_mean, aes(x = N, y = meanN, 
    linetype = "dashed")) +
  geom_ribbon(data = df_gd_ribbon, aes(x = N, ymin = minN, ymax = maxN, 
    fill = "GD with GR")) +
  geom_line(data = df_gd_mean, aes(x = N, y = meanN, 
    linetype = "solid")) +
  scale_x_log10(name = "Number of trials (n)", 
    breaks = trans_breaks("log10", function(x) 10^x),
    labels = trans_format("log10", math_format(10^.x)), limits = c(10, 1e6)) +
  scale_y_log10(name = "Number of blocks (N)",
    breaks = c(1e2, 1e3, 1e4, 1e5, 1e6, 1e7),
    labels = c(expression(10^2), expression(10^3), expression(10^4),
       expression(10^5), expression(10^6), expression(10^7)), 
    limits = c(1e2, 1e7)) +
  scale_linetype_manual(name = "", values = c("dotted", "solid"), 
    labels = c(expression(meanN['CD']), expression(meanN['GD with GR']))) +
  scale_fill_manual(name = "", values = c("grey90", "grey60")) +
  guides(color = FALSE) +
  theme(legend.position = c(0.5, 0.8), legend.direction = "vertical", 
    legend.box = "horizontal", 
    plot.margin = unit(c(0.1, 0.8, 0.2, 0.2), "cm")) +
  theme(legend.text = element_text(size = 12), 
    legend.key.size = unit(3, "line"), legend.key.height = unit(0.6, "line")) +
  theme(legend.title = element_blank())

ggsave("images/binomial/gen_size_n_ribbon.pdf", plot = gen_plot, 
  width = 6, height = 5, dpi = 300, units = "in", device = 'pdf')

ggsave("images/binomial/gen_size_n_ribbon.png", plot = gen_plot, 
  width = 6, height = 5, dpi = 300, units = "in", device = 'png')


