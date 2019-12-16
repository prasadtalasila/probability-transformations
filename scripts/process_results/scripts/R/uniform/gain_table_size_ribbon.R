# script to plot compression gain and deduplication table size 
# for a range of p of uniform distribution
# transformations - classical, GD with GR 1-byte deviation

# input column conventions
# columns: DedupType,Probability,Nblocks,Sdt,CGd
# DedupType - classic dedup, generalized dedup
# Probability - probability of uniform distribution
# Nblocks - number of input blocks
# Sdt - deduplication table size
# CGd - compression gain

library(methods)
library(dplyr, warn.conflicts = FALSE)
library(ggplot2)
library(grid)
library(scales)
library(gridExtra)

df <- read.csv(file = "data/uniform/gain_table_ribbon.csv", 
  header = TRUE, sep = ",")

########################
# Range plot for compression gain

# create ribbon for classic deduplication
df_cd <- df %>% filter(DedupType == "CD") %>% select(Nblocks, CGd) 
df_cd_min <- summarise(group_by(df_cd, Nblocks), min(CGd)) %>% 
  rename(minCG = "min(CGd)")
df_cd_max <- summarise(group_by(df_cd, Nblocks), max(CGd)) %>% 
  rename(maxCG = "max(CGd)")
df_cd_mean <- summarise(group_by(df_cd, Nblocks), mean(CGd)) %>% 
  rename(meanCG = "mean(CGd)")
df_cd_ribbon <- merge(x = df_cd_min, y = df_cd_max, by = "Nblocks", all = TRUE)

# create ribbon for generalized deduplication
df_gd <- df %>% filter(DedupType == "GD with GR") %>% select(Nblocks, CGd) 
df_gd_min <- summarise(group_by(df_gd, Nblocks), min(CGd)) %>% 
  rename(minCG = "min(CGd)")
df_gd_max <- summarise(group_by(df_gd, Nblocks), max(CGd)) %>% 
  rename(maxCG = "max(CGd)")
df_gd_mean <- summarise(group_by(df_gd, Nblocks), mean(CGd)) %>% 
  rename(meanCG = "mean(CGd)")
df_gd_ribbon <- merge(x = df_gd_min, y = df_gd_max, by = "Nblocks", all = TRUE)

gain_plot_cd <- ggplot(df, aes(x = N))
gain_plot_cd <- gain_plot_cd + 
  theme_bw(base_size = 14) +
  geom_ribbon(data = df_cd_ribbon, aes(x = Nblocks, ymin = minCG, 
    ymax = maxCG, fill = "grey90")) +
  geom_line(data = df_cd_mean, aes(x = Nblocks, y = meanCG, 
    linetype = "dashed")) +
  scale_x_log10(name = "", breaks = trans_breaks("log10", function(x) 10^x),
    labels = trans_format("log10", math_format(10^.x))) +
  scale_y_log10(name = "", breaks = c(0.5, 1, 10, 100, 300, 1000),
    labels = c(expression("5x10"^-1), expression(10^0), expression(10^1),
      expression(10^2), expression("3x10"^2), expression(10^3)), 
    limits = c(0.5, 1000)) +
  scale_fill_manual(name = "", values = "grey90") +
  scale_linetype_manual(name = "", values = "dotted") +
  guides(color = FALSE) +
  theme(legend.position = "none", 
    plot.margin = unit(c(0.2, 0.4, -0.3, 0), "cm")) +
  annotate("text", x = 4, y = 100, label = "Classic")


gain_plot_gd <- ggplot(df, aes(x = N))
gain_plot_gd <- gain_plot_gd + 
  theme_bw(base_size = 14) +
  geom_ribbon(data = df_gd_ribbon, aes(x = Nblocks, ymin = minCG, 
    ymax = maxCG, fill = "grey60")) +
  geom_line(data = df_gd_mean, aes(x = Nblocks, y = meanCG, 
    linetype = "solid")) +
  scale_x_log10(name = "", 
    breaks = trans_breaks("log10", function(x) 10^x),
    labels = trans_format("log10", math_format(10^.x)))  +
  scale_y_log10(name = "", breaks = c(0.5, 1, 10, 100, 300, 1000),
    labels = c(expression("5x10"^-1), expression(10^0), expression(10^1),
	  expression(10^2), expression("3x10"^2), expression(10^3)), 
    limits = c(0.5, 1000)) +
  scale_fill_manual(name = "", values = "grey60") +
  scale_linetype_manual(name = "", values = "solid") +
  guides(color = FALSE) +
  theme(legend.position = "none", plot.margin = unit(c(0, 0.4, 0.2, 0), "cm")) +
  annotate("text", x = 4, y = 100, label = "GD with GR")

gain_plot <- grid.arrange(grobs = list(gain_plot_cd, gain_plot_gd), ncols = 1,
  bottom = grid::textGrob("Number of input blocks (N)"),
  left = grid::textGrob("Compression gain (CG)", rot=90)) 

grid::grid.newpage()
grid::grid.draw(gain_plot)
ggsave("images/uniform/CG_ribbon.pdf", plot = gain_plot, 
       width = 6, height = 5, dpi = 300, units = "in", device = 'pdf')

ggsave("images/uniform/CG_ribbon.png", plot = gain_plot, 
       width = 6, height = 5, dpi = 300, units = "in", device = 'png')



########################
# Range plot for deduplication table

# create ribbon for classic deduplication
df_cd <- df %>% filter(DedupType == "CD") %>% select(Nblocks, Sdt) 
df_cd_min <- summarise(group_by(df_cd, Nblocks), min(Sdt)) %>% 
  rename(minSdt = "min(Sdt)")
df_cd_max <- summarise(group_by(df_cd, Nblocks), max(Sdt)) %>% 
  rename(maxSdt = "max(Sdt)")
df_cd_mean <- summarise(group_by(df_cd, Nblocks), mean(Sdt)) %>% 
  rename(meanSdt = "mean(Sdt)")
df_cd_ribbon <- merge(x = df_cd_min, y = df_cd_max, by = "Nblocks", all = TRUE)

# create ribbon for generalized deduplication
df_gd <- df %>% filter(DedupType == "GD with GR") %>% select(Nblocks, Sdt) 
df_gd_min <- summarise(group_by(df_gd, Nblocks), min(Sdt)) %>% 
  rename(minSdt = "min(Sdt)")
df_gd_max <- summarise(group_by(df_gd, Nblocks), max(Sdt)) %>% 
  rename(maxSdt = "max(Sdt)")
df_gd_mean <- summarise(group_by(df_gd, Nblocks), mean(Sdt)) %>% 
  rename(meanSdt = "mean(Sdt)")
df_gd_ribbon <- merge(x = df_gd_min, y = df_gd_max, by = "Nblocks", all = TRUE)

dedup_table_plot_cd <- ggplot(df, aes(x = N))
dedup_table_plot_cd <- dedup_table_plot_cd + 
  theme_bw(base_size = 14) +
  geom_ribbon(data = df_cd_ribbon, aes(x = Nblocks, ymin = minSdt, 
    ymax = maxSdt, fill = "grey90")) +
  geom_line(data = df_cd_mean, aes(x = Nblocks, y = meanSdt, 
    linetype = "dashed")) +
  scale_x_log10(name = "", 
    breaks = trans_breaks("log10", function(x) 10^x),
    labels = trans_format("log10", math_format(10^.x))) +
  scale_y_log10(name = "", 
    breaks = trans_breaks("log10", function(x) 10^x),
    labels = trans_format("log10", math_format(10^.x))) +
  scale_linetype_manual(name = "", values = "dotted") +
  scale_fill_manual(name = "", values = "grey90") +
  guides(color = FALSE) +
  theme(legend.position = "none") +
  theme(legend.title = element_blank(), 
    plot.margin = unit(c(0.2, 0.4, -0.3, 0), "cm")) +
  annotate("text", x = 4, y = 100, label = "Classic")

dedup_table_plot_gd <- ggplot(df, aes(x = N))
dedup_table_plot_gd <- dedup_table_plot_gd + 
  theme_bw(base_size = 14) +
  geom_ribbon(data = df_gd_ribbon, aes(x = Nblocks, ymin = minSdt, 
    ymax = maxSdt, fill = "GD with GR")) +
  geom_line(data = df_gd_mean, aes(x = Nblocks, y = meanSdt, 
    linetype = "solid")) +
  scale_x_log10(name = "", 
    breaks = trans_breaks("log10", function(x) 10^x),
    labels = trans_format("log10", math_format(10^.x)))  +
  scale_y_log10(name = "", 
    breaks = trans_breaks("log10", function(x) 10^x),
    labels = trans_format("log10", math_format(10^.x))) +
  scale_linetype_manual(name = "", values = "solid") +
  scale_fill_manual(name = "", values="grey60") +
  guides(color = FALSE) +
  theme(legend.position = "none") +
  theme(legend.title = element_blank(), 
    plot.margin = unit(c(0, 0.4, 0.2, 0), "cm")) +
  annotate("text", x = 4, y = 100, label = "GD with GR")

dedup_table_plot <- grid.arrange(grobs = list(dedup_table_plot_cd, 
  dedup_table_plot_gd), ncols = 1, 
  bottom = grid::textGrob("Number of input blocks (N)"),
  left = grid::textGrob("Deduplication table size (S)", rot = 90))

ggsave("images/uniform/dedup_table_ribbon.pdf", plot = dedup_table_plot, 
       width = 6, height = 5, dpi = 300, units = "in", device = 'pdf')

ggsave("images/uniform/dedup_table_ribbon.png", plot = dedup_table_plot, 
       width = 6, height = 5, dpi = 300, units = "in", device = 'png')

