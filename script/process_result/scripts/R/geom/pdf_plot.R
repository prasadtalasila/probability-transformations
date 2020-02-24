# script to plot probability density function for experimental case
# p parameter of geometric distribution is fixed at 10^-5
# transformations - native geometric, classical, GD with GR 1-byte deviation

# TODO
# add another case of 0.01 < p < 0.9

# input column conventions
# columns: DedupType,Input,Nblocks,Block,Probability
# DedupType - native, classic dedup, generalized dedup
# Input - probability distribution with parameters
# Nblocks - number of input blocks
# Block - most frequent block number after deduplication
# Probability - probability of the most frequent block

library(methods)
library(ggplot2)
library(scales)

df <- read.csv(file = "data/geom/pdf.csv", header = TRUE, sep = ",")

cols <- c("DedupType", "Input")
df$curves <- do.call(paste, c(df[cols], sep = ","))

labels_legend = c(bquote("CD"), bquote("GD with GR"), bquote("Native"))
line_types = c("dotdash", "dashed", "solid")
point_shapes = c(1, 0, 2)

pdf_plot <- ggplot(df, aes(x = Block, y = Probability, group = curves, 
  lty = curves, shape = curves))
pdf_plot <- pdf_plot + 
  theme_bw(base_size = 12) +
  geom_point(size = 1, color = "red") + 
  geom_smooth(se = FALSE, colour = "black") +
  scale_x_continuous(name = "Chunk number", breaks = c(1, 10, 28, 50, 100), 
    limits = c(1, 100)) +
  scale_y_log10(name = "Probability", 
    breaks = c(1e-6, 1e-5, 1e-4, 1e-3, 1e-2),
    labels = c(expression(10^-6), expression(10^-5), expression(10^-4),
	  expression(10^-3), expression(10^-2)), limits = c(1e-6, 1e-2)) +
  scale_linetype_manual(values = line_types, labels = labels_legend) +
  scale_shape_manual(values = point_shapes, labels = labels_legend) +
  guides(color = FALSE) +
  theme(legend.position = c(0.7, 0.5), legend.direction = "vertical", 
    legend.box = "horizontal", 
    plot.margin = unit(c(0.1, 0.5, 0.1, 0.2), "cm")) +
  theme(legend.text = element_text(size = 8), legend.key.size = unit(3, "line"),
    legend.key.height = unit(0.6, "line")) +
  theme(legend.title = element_blank())

ggsave("images/geom/pdf.pdf", plot = pdf_plot, 
  width = 6, height = 5, dpi = 300, units = "in", device = 'pdf')

ggsave("images/geom/pdf.png", plot = pdf_plot, 
  width = 6, height = 5, dpi = 300, units = "in", device = 'png')

