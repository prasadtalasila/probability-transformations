# script to plot CG for three different probability distributions of the input blocks 
# input data models - binomial, geometric and uniform probability distributions

library(methods)
library(ggplot2)
library(scales)

# read the results into data frame
df <- read.csv(file="data/uniform/pdf.csv", header=TRUE, sep=",")

#columns: DedupType, Input Source Model,N,Sdt,CG
# DedupType - classic dedup, generalized dedup
# Input Source Model - probability distribution with parameters
# N = number of input blocks
# Sdt = deduplication table size
# CG = compression gain

cols <- c("DedupType", "Input")
df$curves <- do.call(paste, c(df[cols], sep = ","))

labels_legend=c(bquote("CD, uniform with p = "~10^-3), 
                bquote("CD, uniform with p = "~10^-5), 
                bquote("GD with GR, uniform with p = "~10^-3),
                bquote("GD with GR, uniform with p = "~10^-5))
line_types=c("dotted", "dotted", "solid", "solid")
point_shapes=c(1,2,1,2)

pdf_plot <- ggplot(df, aes(x = Block, y = Probability, group = curves, lty = curves, shape = curves))
pdf_plot <- pdf_plot + 
  theme_bw(base_size = 12) +
  geom_point(size = 1.2, color="red") + 
  geom_line(size=1) + 
  scale_x_continuous(name = "Chunk number", breaks = c(1,4,30,50,100), limits = c(1,100))  +
  scale_y_log10(name = "Probability", 
                breaks = trans_breaks("log10", function(x) 10^x),
                labels = trans_format("log10", math_format(10^.x)), limits = c(1e-5,1))  +
  scale_linetype_manual(values=line_types, labels = labels_legend) +
  scale_shape_manual(values = point_shapes, labels = labels_legend) +
  #scale_linetype_manual(values=line_types) +
  #scale_shape_manual(values = point_shapes) +
  theme(legend.position = c(0.65,0.8), legend.direction="vertical", legend.box = "horizontal", 
        plot.margin = unit(c(0.1,0.5,0.1,0.2), "cm")) +
  guides(color=FALSE) +
  theme(legend.text=element_text(size=12), legend.key.size = unit(3, "line"), legend.key.height = unit(0.6, "line")) +
  theme(legend.title=element_blank())

ggsave("images/uniform/pdf.pdf", plot = pdf_plot, 
       width = 6, height = 5, dpi = 300, units = "in", 
       device='pdf')

ggsave("images/uniform/pdf.png", plot = pdf_plot, 
       width = 6, height = 5, dpi = 300, units = "in", 
       device='png')

