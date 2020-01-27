# script to plot generation size for a range of 
# lambda parameter of poisson distribution
# transformations - classical, GD with GR 1-byte deviation

# input column conventions
# columns: dedup_type,execution_mode,distribution,p,generation_size
# dedup_type - CD, GD with GR
# execution_mode - sequential or concurrent
# distribution - uniform distribution
# min - min parameter of uniform distribution
# max - max parameter of uniform distribution
# generation_size - number of input blocks required to achieve
#  a compression gain of 100.

library(methods)
library(dplyr, warn.conflicts = FALSE)
library(ggplot2)
library(scales)

df <- read.csv(file = "data/gen_size/uniform.csv", 
               header = TRUE, sep = ",")
# convert max into probability (p)
p <- 1/df$max
df$p <- p

labels_legend = c("CD", "GD with GR")
line_types = c("dotted", "solid")

gen_plot <- ggplot(df, aes(x = p, y = generation_size, lty = dedup_type))
gen_plot <- gen_plot + 
  theme_bw(base_size = 12) +
  geom_line(size = 1) + 
  scale_x_log10(name = "Probability (p)", 
    breaks = c(1e-6,1e-5, 1e-4, 1e-3, 1e-2, 0.1),
    labels = c(expression(10^-6), expression(10^-5), expression(10^-4), 
	  expression(10^-3), expression(10^-2), expression(10^-1)), 
    limits = c(1e-6, 0.1)) +
  scale_y_log10(name = "Number of blocks (N)",
    breaks = c(10,1e2, 1e3, 1e4, 1e5, 1e6, 1e7, 1e8),
    labels = c(10, expression(10^2), expression(10^3), expression(10^4), 
	  expression(10^5), expression(10^6), expression(10^7), expression(10^8)), 
    limits = c(10, 1e8)) +
  scale_linetype_manual(values = line_types, labels = labels_legend) +
  guides(color = FALSE) +
  theme(legend.position = c(0.8, 0.8), legend.direction = "vertical", 
    legend.box = "horizontal", 
    plot.margin = unit(c(0.1, 0.5, 0.1, 0.2), "cm")) +
  theme(legend.text = element_text(size = 8), legend.key.size = unit(3, "line"),
    legend.key.height = unit(0.6, "line")) +
  theme(legend.title = element_blank())

ggsave("images/uniform/gen_size.pdf", plot = gen_plot, 
       width = 6, height = 5, dpi = 300, units = "in", device = 'pdf')

ggsave("images/uniform/gen_size.png", plot = gen_plot, 
       width = 6, height = 5, dpi = 300, units = "in", device = 'png')

