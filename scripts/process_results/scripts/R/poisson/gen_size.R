# script to plot generation size for a range of 
# lambda parameter of poisson distribution
# transformations - classical, GD with GR 1-byte deviation

# input column conventions
# columns: dedup_type,execution_mode,distribution,p,generation_size
# dedup_type - CD, GD with GR
# execution_mode - sequential or concurrent
# distribution - poisson distribution
# lambda - lambda parameter of poisson distribution
# generation_size - number of input blocks required to achieve
#  a compression gain of 100.

library(methods)
library(dplyr, warn.conflicts = FALSE)
library(ggplot2)
library(scales)

df <- read.csv(file = "data/gen_size/poisson.csv", 
               header = TRUE, sep = ",")


labels_legend = c("CD", "GD with GR")
line_types = c("dotted", "solid")

gen_plot <- ggplot(df, aes(x = lambda, y = generation_size, lty = dedup_type))
gen_plot <- gen_plot + 
  theme_bw(base_size = 12) +
  geom_line(size = 1) + 
  scale_x_log10(name = bquote(lambda), limits = c(1, 10)) +
  scale_y_log10(name = "Number of blocks (N)",
    breaks = c(10,1e2, 1e3, 1e4),
    labels = c(10, expression(10^2), expression(10^3), expression(10^4)), 
    limits = c(10, 1e4)) +
  scale_linetype_manual(values = line_types, labels = labels_legend) +
  guides(color = FALSE) +
  theme(legend.position = c(0.3, 0.8), legend.direction = "vertical", 
    legend.box = "horizontal", 
    plot.margin = unit(c(0.1, 0.5, 0.1, 0.2), "cm")) +
  theme(legend.text = element_text(size = 8), legend.key.size = unit(3, "line"),
    legend.key.height = unit(0.6, "line")) +
  theme(legend.title = element_blank())

ggsave("images/poisson/gen_size.pdf", plot = gen_plot, 
       width = 6, height = 5, dpi = 300, units = "in", device = 'pdf')

ggsave("images/poisson/gen_size.png", plot = gen_plot, 
       width = 6, height = 5, dpi = 300, units = "in", device = 'png')

