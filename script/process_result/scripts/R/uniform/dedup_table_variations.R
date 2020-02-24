# script to plot CG for three different probability distributions of the input blocks 
# input data models - binomial, geometric and uniform probability distributions

library(methods)
library(ggplot2)
library(scales)

# read the results into data frame
df <- read.csv(file="data/uniform/dedup_table_variations.csv", header=TRUE, sep=",")

cols <- c("DedupType", "Nblocks")
df$curves <- do.call(paste, c(df[cols], sep = ","))

labels_legend=c(bquote("CD, N = "~10^4), 
                bquote("CD, N = "~10^7), 
                bquote("GD with GR, N = "~10^4), 
                bquote("GD with GR, N = "~10^7))
line_types=c("dotted", "dotted", "solid", "solid")
point_shapes=c(1,2,1,2)

dedup_table_plot <- ggplot(df, aes(x = Probability, y = Sdt, group = curves, lty = curves, shape = curves))
dedup_table_plot <- dedup_table_plot + 
  theme_bw(base_size = 12) +
  #geom_line(size=1) + 
  geom_point(size = 1.2, color="red") + 
  geom_smooth(se=FALSE, colour="black") +
  scale_x_log10(name = "Probability (p)", 
                breaks = trans_breaks("log10", function(x) 10^x),
                labels = trans_format("log10", math_format(10^.x)), limits = c(1e-6,0.1))  +
  scale_y_log10(name = "Deduplication table size (S)", 
                breaks = c(1,10,10e2,10e3,10e4,10e5),
                labels = c(expression(10^0),expression(10^1),expression(10^2),expression(10^3),
                           expression(10^4),expression(10^5)), limits = c(1,1e5))  +
  scale_linetype_manual(values=line_types, labels = labels_legend) +
  scale_shape_manual(values = point_shapes, labels = labels_legend) +
  theme(legend.position = c(0.6,0.8), legend.direction="vertical", legend.box = "horizontal", 
        plot.margin = unit(c(0.1,0.5,0.1,0.2), "cm")) +
  guides(color=FALSE) +
  theme(legend.text=element_text(size=8), legend.key.size = unit(3, "line"), legend.key.height = unit(0.6, "line")) +
  theme(legend.title=element_blank())

ggsave("images/uniform/dedup_table_variations.pdf", plot = dedup_table_plot, 
       width = 6, height = 5, dpi = 300, units = "in", 
       device='pdf')

ggsave("images/uniform/dedup_table_variations.png", plot = dedup_table_plot, 
       width = 6, height = 5, dpi = 300, units = "in", 
       device='png')


