# script to plot compression gain and deduplication table size 
# for binomial, geometric, poisson and uniform distributions
# transformations - classical, GD with GR 1-byte deviation

# input column conventions
# columns: DedupType,Input,Nblocks,Sdt,CGd
# DedupType - classic dedup, generalized dedup
# Input - probability distribution with parameters
# Nblocks - number of input blocks
# Sdt - deduplication table size
# CGd - compression gain

library(methods)
library(ggplot2)
library(scales)

df <- read.csv(file = "data/set-1/data.csv", header = TRUE, sep = ",")

cols <- c("DedupType", "Input")
df$curves <- do.call(paste, c(df[cols], sep = ","))

labels_legend = c(bquote("CD, binomial with n = "~10^5~"and p = 0.5"), 
  bquote("CD, geometric with p = "~10^-5), 
  bquote("CD, poisson with "*lambda*" = 1"), 
  bquote("CD, uniform with p = "~10^-5),
  bquote("GD with GR, binomial with n = "~10^5~"and p = 0.5"),
  bquote("GD with GR, geometric with p = "~10^-5),
  bquote("GD with GR, poisson with "*lambda*" = 1"), 
  bquote("GD with GR, uniform with p = "~10^-5))
line_types = c("dotted", "dotted", "dotted", "dotted", 
  "solid", "solid", "solid", "solid")
point_shapes = c(1, 2, 3, 6, 1, 2, 3, 6)

gain_plot <- ggplot(df, aes(x = Nblocks, y = CGd, group = curves, 
  lty = curves, shape = curves))
gain_plot <- gain_plot + 
  theme_bw(base_size = 12) +
  geom_line(size = 1) + 
  geom_point(size = 1.2, color = "red") + 
  scale_x_log10(name = "Number of input chunks (N)", 
    breaks = trans_breaks("log10", function(x) 10^x),
    labels = trans_format("log10", math_format(10^.x)), limits = c(1, 1e10)) +
  scale_y_log10(name = "Compression gain (CG)", 
    breaks = c(0.5, 1, 10, 100, 300, 1000),
    labels = c(expression("5x10"^-1), expression(10^0), expression(10^1),
      expression(10^2), expression("3x10"^2), expression(10^3)), 
    limits = c(0.5, 1000)) +
  scale_linetype_manual(values = line_types, labels = labels_legend) +
  scale_shape_manual(values = point_shapes, labels = labels_legend) +
  guides(color = FALSE) +
  theme(legend.position = "bottom", legend.direction = "vertical", 
    legend.box = "horizontal", 
    plot.margin = unit(c(0.1, 0.5, 0.1, 0.2), "cm")) +
  theme(legend.text = element_text(size = 12), 
    legend.key.size = unit(3, "line"), legend.key.height = unit(0.6, "line")) +
  theme(legend.title = element_blank())

ggsave("images/set-1/CG.pdf", plot = gain_plot, 
       width = 6, height = 5, dpi = 300, units = "in", device = 'pdf')

ggsave("images/set-1/CG.png", plot = gain_plot, 
       width = 6, height = 5, dpi = 300, units = "in", device = 'png')


dedup_table_plot <- ggplot(df, aes(x = Nblocks, y = Sdt, group = curves, 
  lty = curves, shape = curves))
dedup_table_plot <- dedup_table_plot + 
  theme_bw(base_size = 12) +
  geom_point(size = 1, color = "red") + 
  geom_smooth(se = FALSE, colour = "black") +
  scale_x_log10(name = "Number of input chunks (N)", 
    breaks = trans_breaks("log10", function(x) 10^x),
    labels = trans_format("log10", math_format(10^.x)), limits = c(1,1e10)) +
  scale_y_log10(name = "Deduplication table size (S)", 
    breaks = c(1, 10, 100, 300, 1000, 1e4, 1e5, 1e6, 1e7),
    labels = c(expression(10^0), expression(10^1), expression(10^2), 
      expression("3x10"^2), expression(10^3), expression(10^4),
      expression(10^5), expression(10^6), expression(10^7)), 
    limits = c(1, 1e7)) +
  scale_linetype_manual(values = line_types, labels = labels_legend) +
  scale_shape_manual(values = point_shapes, labels = labels_legend) +
  guides(color = FALSE) +
  theme(legend.position = "bottom", legend.direction = "vertical", 
    legend.box = "horizontal", 
    plot.margin = unit(c(0.1, 0.5, 0.1, 0.2), "cm")) +
  theme(legend.text = element_text(size = 12), 
    legend.key.size = unit(3, "line"), 
    legend.key.height = unit(0.6, "line")) +
  theme(legend.title = element_blank())
  
ggsave("images/set-1/dedup_table.pdf", plot = dedup_table_plot, 
       width = 6, height = 5, dpi = 300, units = "in", device = 'pdf')

ggsave("images/set-1/dedup_table.png", plot = dedup_table_plot, 
       width = 6, height = 5, dpi = 300, units = "in", device = 'png')

