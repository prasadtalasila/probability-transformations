# script to plot compression gain and deduplication table size 
# for a range of lambda of poisson distribution
# transformations - classical, GD with GR 1-byte deviation

# input column conventions
# columns: DedupType,Input,Nblocks,Sdt,CGd
# DedupType - classic dedup, generalized dedup
# lambda - lambda parameter of poisson distribution
# Nblocks - number of input blocks
# Sdt - deduplication table size
# CGd - compression gain

library(methods)
library(dplyr, warn.conflicts = FALSE)
library(ggplot2)
library(grid)
library(scales)
library(gridExtra)

df <- read.csv(file = "data/poisson/gain_table_ribbon.csv", 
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

gain_plot <- ggplot(df)
gain_plot <- gain_plot + 
  theme_bw(base_size = 12) +
  geom_ribbon(data = df_cd_ribbon, aes(x = Nblocks, ymin = minCG, 
    ymax = maxCG, fill = "CD")) +
  geom_line(data = df_cd_mean, aes(x = Nblocks, y = meanCG, 
    linetype = "dashed")) +
  geom_ribbon(data = df_gd_ribbon, aes(x = Nblocks, ymin = minCG, 
    ymax = maxCG, fill = "GD with GR")) +
  geom_line(data = df_gd_mean, aes(x = Nblocks, y = meanCG, 
    linetype = "solid")) +
  scale_x_log10(name = "Number of input chunks (N)", 
    breaks = trans_breaks("log10", function(x) 10^x),
    labels = trans_format("log10", math_format(10^.x)), limits = c(1, 1e8)) +
  scale_y_log10(name = "Compression gain (CG)", 
    breaks = c(0.5, 1, 10, 100, 300, 1e3),
    labels = c(expression("5x10"^-1), expression(10^0), expression(10^1),
      expression(10^2), expression("3x10"^2), expression(10^3)), 
    limits = c(0.5, 1000)) +
  scale_linetype_manual(name = "", values = c("dotted", "solid"), 
	labels = c(expression(meanCG['CD']), expression(meanCG['GD with GR']))) +
  scale_fill_manual(name = "", values = c("grey90", "grey60")) +
  theme(legend.position = c(0.74, 0.4), legend.direction = "vertical", 
    legend.box = "vertical", 
    plot.margin = unit(c(0.1, 0.8, 0.2, 0.2), "cm")) +
  guides(color = FALSE) +
  theme(legend.text = element_text(size = 12), 
    legend.key.size = unit(3, "line"), 
	legend.key.height = unit(0.6, "line")) +
  theme(legend.title = element_blank())

ggsave("images/poisson/CG_ribbon.pdf", plot = gain_plot, 
       width = 6, height = 5, dpi = 300, units = "in", device = 'pdf')

ggsave("images/poisson/CG_ribbon.png", plot = gain_plot, 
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

dedup_table_plot <- ggplot(df)
dedup_table_plot <- dedup_table_plot + 
  theme_bw(base_size = 12) +
  geom_ribbon(data = df_cd_ribbon, aes(x = Nblocks, ymin = minSdt, 
    ymax = maxSdt, fill = "CD")) +
  geom_line(data = df_cd_mean, aes(x = Nblocks, y = meanSdt, 
    linetype = "dashed")) +
  geom_ribbon(data = df_gd_ribbon, aes(x = Nblocks, ymin = minSdt, 
    ymax = maxSdt, fill = "GD with GR")) +
  geom_line(data = df_gd_mean, aes(x = Nblocks, y = meanSdt, 
    linetype = "solid")) +
  scale_x_log10(name = "Number of input chunks (N)", 
    breaks = trans_breaks("log10", function(x) 10^x),
    labels = trans_format("log10", math_format(10^.x)), limits = c(1,1e8)) +
  scale_y_log10(name = "Deduplication table size (S)", 
    breaks = c(0.5, 1, 10, 50, 100, 200),
    labels = c(expression("5x10"^-1), expression(10^0), expression(10^1),
	  expression(50), expression(10^2), expression("2x10"^2)), 
    limits = c(0.5, 200)) +
  scale_linetype_manual(name = "", values = c("dotted", "solid"), 
	labels = c(expression(meanS['CD']), expression(meanS['GD with GR']))) +
  scale_fill_manual(name = "", values = c("grey90", "grey60")) +
  theme(legend.position = c(0.7, 0.3), legend.direction = "vertical", 
    legend.box = "vertical", legend.spacing.y = unit(0.5, 'cm'), 
    plot.margin = unit(c(0.1, 0.8, 0.2, 0.2), "cm")) +
  theme(legend.text = element_text(size = 12), 
    legend.key.size = unit(3, "line"), 
	legend.key.height = unit(0.6, "line")) +
  theme(legend.title = element_blank()) +
  guides(color = FALSE, fill = FALSE) +
  annotate("text", x = 1e4, y = 10, label = "CD")
  
ggsave("images/poisson/dedup_table_ribbon.pdf", plot = dedup_table_plot, 
       width = 6, height = 5, dpi = 300, units = "in", device = 'pdf')

ggsave("images/poisson/dedup_table_ribbon.png", plot = dedup_table_plot, 
       width = 6, height = 5, dpi = 300, units = "in", device = 'png')

