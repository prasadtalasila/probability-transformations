# script to plot probability density function for experimental case
# p parameter of geometric distribution is fixed at 10^-5
# transformations - native poisson, classical, GD with GR 1-byte deviation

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

# read the results into data frame
df <- read.csv(file = "data/poisson/pdf.csv", header = TRUE, sep = ",", 
  colClasses = c(NA, NA, "NULL", NA, NA))

cols <- c("DedupType", "Input")
df$curves <- do.call(paste, c(df[cols], sep = ","))

labels_legend = c(bquote("CD, poisson with "*lambda*" = 1"), 
  bquote("CD, poisson with "*lambda*" = 10"), 
  bquote("GD with GR, poisson with "*lambda*" = 1"), 
  bquote("GD with GR, poisson with "*lambda*" = 10"),
  bquote("Native, poisson with "*lambda*" = 1"), 
  bquote("Native, poisson with "*lambda*" = 10"))
line_types = c("dotted", "dotted", "solid", "solid", "dotdash", "dotdash")
point_shapes = c(1, 2, 1, 2, 1, 2)

pdf_plot <- ggplot(df, aes(x = Block, y = Probability, group = curves, 
  lty = curves, shape = curves))
pdf_plot <- pdf_plot + 
  theme_bw(base_size = 12) +
  geom_point(size = 1, color = "red") + 
  geom_smooth(se = FALSE, colour = "black") +
  annotate("rect", xmin = 0.8, xmax = 1.2, ymin = 0.95, ymax = 1.05) +
  scale_x_continuous(name = "Chunk number", breaks = c(1, 10, 20, 30, 40, 50), 
    limits = c(1,50)) +
  scale_y_log10(name = "Probability", 
    breaks = trans_breaks("log10", function(x) 10^x),
    labels = trans_format("log10", math_format(10^.x)), limits = c(1e-7,1.2)) +
  scale_linetype_manual(values = line_types, labels = labels_legend) +
  scale_shape_manual(values = point_shapes, labels = labels_legend) +
  guides(color = FALSE) +
  theme(legend.position = c(0.67, 0.83), legend.direction = "vertical", 
    legend.box = "horizontal", 
    plot.margin = unit(c(0.1, 0.5, 0.1, 0.2), "cm")) +
  theme(legend.text = element_text(size = 12), 
    legend.key.size = unit(3, "line"), 
	legend.key.height = unit(0.6, "line")) +
  theme(legend.title = element_blank()) +
  annotate("text", x = 6, y = 1, label = "GD with GR")

ggsave("images/poisson/pdf.pdf", plot = pdf_plot, 
       width = 6, height = 5, dpi = 300, units = "in", device = 'pdf')

ggsave("images/poisson/pdf.png", plot = pdf_plot, 
       width = 6, height = 5, dpi = 300, units = "in", device = 'png')
