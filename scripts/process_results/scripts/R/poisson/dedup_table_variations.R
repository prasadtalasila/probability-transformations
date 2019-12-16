# script to plot dedup table variations for geometric distribution
# the lambda parameter of geometric distribution is varied
# transformations - classical, GD with GR 1-byte deviation

# input column conventions
# columns: DedupType,Lambda,Nblocks,Sdt
# DedupType - classic dedup, generalized dedup
# Lambda - lambda parameter of poisson distribution
# Nblocks - number of input blocks
# Sdt - deduplication table size

library(methods)
library(ggplot2)
library(scales)

df <- read.csv(file = "data/poisson/dedup_table_variations.csv", 
  header = TRUE, sep = ",")

cols <- c("DedupType", "Nblocks")
df$curves <- do.call(paste, c(df[cols], sep = ","))

labels_legend = c(bquote("CD, N = "~10^4), 
  bquote("CD, N = "~10^7), 
  bquote("GD with GR, N = "~10^4), 
  bquote("GD with GR, N = "~10^7))
line_types = c("dotted", "dotted", "solid", "solid")
point_shapes = c(1, 2, 1, 2)

dedup_table_plot <- ggplot(df, aes(x = Lambda, y = Sdt, group = curves, 
  lty = curves, shape = curves))
dedup_table_plot <- dedup_table_plot + 
  theme_bw(base_size = 12) +
  geom_point(size = 1.2, color = "red") + 
  geom_smooth(se = FALSE, colour = "black") +
  scale_x_log10(name = bquote(lambda), limits = c(1, 10)) +
  scale_y_log10(name = "Deduplication table size (S)", 
    breaks = c(1, 10, 20, 40),
    labels = c(1, 10, 20, 40), limits = c(1, 40)) +
  scale_linetype_manual(values = line_types, labels = labels_legend) +
  scale_shape_manual(values = point_shapes, labels = labels_legend) +
  guides(color = FALSE) +
  theme(legend.position = c(0.2, 0.9), legend.direction = "vertical", 
    legend.box = "horizontal", 
    plot.margin = unit(c(0.1, 0.5, 0.1, 0.2), "cm")) +
  theme(legend.text = element_text(size = 8), legend.key.size = unit(3, "line"),
    legend.key.height = unit(0.6, "line")) +
  theme(legend.title = element_blank())

ggsave("images/poisson/dedup_table_variations.pdf", plot = dedup_table_plot, 
       width = 6, height = 5, dpi = 300, units = "in", device = 'pdf')

ggsave("images/poisson/dedup_table_variations.png", plot = dedup_table_plot, 
       width = 6, height = 5, dpi = 300, units = "in", device = 'png')


