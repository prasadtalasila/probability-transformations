# script to plot probability density function for experimental case
# both n and p parameters of binomial distribution are varied
# transformations - native binomial, classical, GD with GR 1-byte deviation

# input column conventions
# columns: DedupType,Input,Nblocks,Block,Probability
# DedupType - native, classic dedup, generalized dedup
# Input - probability distribution with parameters
# Nblocks - number of input blocks
# Block - most frequent block number after deduplication
# Probability - probability of the most frequent block

library(methods)
library(dplyr, warn.conflicts = FALSE)
library(ggplot2)
library(scales)

df <- read.csv(file = "data/binomial/pdf.csv", header = TRUE, sep = ",")
df <- df %>% filter(df$Probability != 0)

cols <- c("DedupType", "Input")
df$curves <- do.call(paste, c(df[cols], sep = ","))

labels_legend = c(bquote("Native, binomial with (n,p) = (100,0.1)"), 
  bquote("Native, binomial with (n,p) = (50,0.5)"), 
  bquote("CD, binomial with (n,p) = (100,0.1)"), 
  bquote("CD, binomial with (n,p) = (50,0.5)"), 
  bquote("GD with GR, binomial with (n,p) = (100,0.1)"),
  bquote("GD with GR, binomial with (n,p) = (50,0.5)"))
line_types = c("dotted", "dotted", "dashed", "dashed", "solid", "solid")
point_shapes = c(1, 2, 1, 2, 1, 2)

pdf_plot <- ggplot(df, aes(x = Block, y = Probability, group = curves, 
  lty = curves, shape = curves))
pdf_plot <- pdf_plot + 
  theme_bw(base_size = 12) +
  annotate("rect", xmin = 0.8, xmax = 1.2, ymin = 0.95, ymax = 1.05) +
  geom_point(size = 1, color = "red") + 
  geom_smooth(se = FALSE, colour = "black") +
  scale_x_continuous(name = "Chunk number", breaks = c(1, 10, 20, 30, 40), 
    limits = c(1, 40)) +
  scale_y_log10(name = "Probability", 
    breaks = trans_breaks("log10", function(x) 10^x),
    labels = trans_format("log10", math_format(10^.x)), limits = c(1e-4, 10)) +
  scale_linetype_manual(values = line_types, labels = labels_legend) +
  scale_shape_manual(values = point_shapes, labels = labels_legend) +
  theme(legend.position = c(0.65, 0.85), legend.direction = "vertical", 
    legend.box = "horizontal", 
    plot.margin = unit(c(0.1, 0.5, 0.1, 0.2), "cm")) +
  guides(color = FALSE) +
  theme(legend.text = element_text(size = 8), legend.key.size = unit(3, "line"),
  legend.key.height = unit(0.6, "line")) +
  theme(legend.title = element_blank()) +
  annotate("text", x = 5, y = 1, label = "GD with GR")

ggsave("images/binomial/pdf.pdf", plot = pdf_plot, 
  width = 6, height = 5, dpi = 300, units = "in", device = 'pdf')

ggsave("images/binomial/pdf.png", plot = pdf_plot, 
       width = 6, height = 5, dpi = 300, units = "in", device = 'png')

