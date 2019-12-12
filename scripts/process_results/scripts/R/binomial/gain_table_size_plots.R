# script to plot CG for three different probability distributions of the input blocks 
# input data models - binomial, geometric and uniform probability distributions

library(methods)
library(ggplot2)
library(scales)

# read the results into data frame
df <- read.csv(file="data/binomial/gain_table.csv", header=TRUE, sep=",")

#columns: DedupType, Input Source Model,N,Sdt,CG
# DedupType - classic dedup, generalized dedup
# Input Source Model - probability distribution with parameters
# N = number of input blocks
# Sdt = deduplication table size
# CG = compression gain

cols <- c("DedupType", "Input")
df$curves <- do.call(paste, c(df[cols], sep = ","))

labels_legend=c(bquote("CD, binomial with n = "~10^5~"and p = 0.5"), 
                bquote("CD, binomial with n = "~10^3~"and p = 0.5"), 
                bquote("GD with GR, binomial with n = "~10^5~"and p = 0.5"),
                bquote("GD with GR, binomial with n = "~10^3~"and p = 0.5"))
line_types=c("dotted", "dotted", "solid", "solid")
point_shapes=c(1,2,1,2)

gain_plot <- ggplot(df, aes(x = Nblocks, y = CGd, group = curves, lty = curves, shape = curves))
gain_plot <- gain_plot + 
  theme_bw(base_size = 12) +
  #geom_line(size=1) + 
  geom_point(size = 1.2, color="red") + 
  geom_smooth(colour="black") +
  scale_x_log10(name = "Number of input chunks (N)", 
                breaks = trans_breaks("log10", function(x) 10^x),
                labels = trans_format("log10", math_format(10^.x)), limits = c(1,1e10))  +
  scale_y_log10(name = "Compression gain (CG)", 
                breaks = c(0.5,1,10,100,300,1e3),
                labels = c(expression("5x10"^-1),expression(10^0),expression(10^1),
						   expression(10^2),expression("3x10"^2),
                           expression(10^3)), limits = c(0.5,1000))  +
  scale_linetype_manual(values=line_types, labels = labels_legend) +
  scale_shape_manual(values = point_shapes, labels = labels_legend) +
  theme(legend.position = c(0.65,0.16), legend.direction="vertical", legend.box = "horizontal", 
        plot.margin = unit(c(0.1,0.5,0.1,0.2), "cm")) +
  guides(color=FALSE) +
  theme(legend.text=element_text(size=8), legend.key.size = unit(3, "line"), legend.key.height = unit(0.6, "line")) +
  theme(legend.title=element_blank())

ggsave("images/binomial/CG.pdf", plot = gain_plot, 
       width = 6, height = 5, dpi = 300, units = "in", 
       device='pdf')

ggsave("images/binomial/CG.png", plot = gain_plot, 
       width = 6, height = 5, dpi = 300, units = "in", 
       device='png')


dedup_table_plot <- ggplot(df, aes(x = Nblocks, y = Sdt, group = curves, lty = curves, shape = curves))
dedup_table_plot <- dedup_table_plot + 
                    theme_bw(base_size = 12) +
                    #geom_line(size=1) + 
                    geom_point(size = 1.2, color="red") + 
					geom_smooth(colour="black") +
                    scale_x_log10(name = "Number of input chunks (N)", 
                                  breaks = trans_breaks("log10", function(x) 10^x),
                                  labels = trans_format("log10", math_format(10^.x)), limits = c(1,1e10))  +
                    scale_y_log10(name = "Deduplication table size (S)", 
                                  breaks = c(1,10,100,300,1000,1e4,5%*%1e4),
                                  labels = c(expression(10^0),expression(10^1),expression(10^2),expression("3x10"^2),
                                             expression(10^3),expression(10^4),expression(5%*%10^4)),
                                             limits = c(1,5%*%1e4))  +
				    scale_linetype_manual(values=line_types, labels = labels_legend) +
					scale_shape_manual(values = point_shapes, labels = labels_legend) +
                    theme(legend.position = c(0.6,0.8), legend.direction="vertical", legend.box = "horizontal", 
                          plot.margin = unit(c(0.1,0.5,0.1,0.2), "cm")) +
                    guides(color=FALSE) +
                    theme(legend.text=element_text(size=8), legend.key.size = unit(3, "line"), legend.key.height = unit(0.6, "line")) +
                    theme(legend.title=element_blank())
  
ggsave("images/binomial/dedup_table.pdf", plot = dedup_table_plot, 
       width = 6, height = 5, dpi = 300, units = "in", 
       device='pdf')

ggsave("images/binomial/dedup_table.png", plot = dedup_table_plot, 
       width = 6, height = 5, dpi = 300, units = "in", 
       device='png')

