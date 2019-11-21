# script to plot CG for three different probability distributions of the input blocks 
# input data models - binomial, geometric and uniform probability distributions

library(methods)
library(ggplot2)
library(scales)

# read the results into data frame
df <- read.csv(file="data/binomial/pdf.csv", header=TRUE, sep=",")

#columns: DedupType, Input Source Model,N,Sdt,CG
# DedupType - classic dedup, generalized dedup
# Input Source Model - probability distribution with parameters
# N = number of input blocks
# Sdt = deduplication table size
# CG = compression gain

cols <- c("DedupType", "Input")
df$curves <- do.call(paste, c(df[cols], sep = ","))

labels_legend=c(bquote("CD, binomial with N = "~9%*%10^5~"and p = 0.9"), 
                bquote("CD, binomial with N = 100 and p = 0.1"), 
                bquote("GD with GR, binomial with N = "~9%*%10^5~"and p = 0.9"),
                bquote("GD with GR, binomial with N = 100 and p = 0.1"))
line_types=c("dotted", "dotted", "solid", "solid")
point_shapes=c(1,2,1,2)

pdf_plot <- ggplot(df, aes(x = Block, y = Probability, group = curves, lty = curves, shape = curves))
pdf_plot <- pdf_plot + 
  theme_bw(base_size = 12) +
  geom_line(size=1) + 
  geom_point(size = 1.2, color="red") + 
  #scale_x_log10(name = "Most Frequent Chunks", limits = c(1,40))  +
  scale_y_log10(name = "Probability", 
                breaks = trans_breaks("log10", function(x) 10^x),
                labels = trans_format("log10", math_format(10^.x)))  +
  scale_linetype_manual(values=line_types, labels = labels_legend) +
  scale_shape_manual(values = point_shapes, labels = labels_legend) +
  theme(legend.position = c(0.65,0.85), legend.direction="vertical", legend.box = "horizontal", 
        plot.margin = unit(c(0.1,0.5,0.1,0.2), "cm")) +
  guides(color=FALSE) +
  theme(legend.text=element_text(size=8), legend.key.size = unit(3, "line"), legend.key.height = unit(0.6, "line")) +
  theme(legend.title=element_blank())

ggsave("images/binomial/pdf.pdf", plot = pdf_plot, 
       width = 6, height = 5, dpi = 300, units = "in", 
       device='pdf')

ggsave("images/binomial/pdf.png", plot = pdf_plot, 
       width = 6, height = 5, dpi = 300, units = "in", 
       device='png')

