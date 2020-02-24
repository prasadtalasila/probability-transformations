# script to plot dedup table variations for binomial distribution
# both n and p parameters of binomial distribution are varied
# transformations - classical, GD with GR 1-byte deviation

# input column conventions
# columns: DedupType,N,Probability,Sdt
# DedupType - classic dedup, generalized dedup
# N - n parameter of binomial distribution (n,p)
# Probability - p parameter of binomial distribution (n,p)
# Nblocks - number of input blocks
# Sdt - deduplication table size

library(methods)
library(ggplot2)
library(scales)

# plot dedup table vs n of binomial distribution
df <- read.csv(file = "data/binomial/dedup_table_variations_n.csv", 
  header = TRUE, sep = ",")

cols <- c("DedupType", "Nblocks")
df$curves <- do.call(paste, c(df[cols], sep = ","))

labels_legend = c(bquote("CD, N = "~10^8), bquote("GD with GR, N = "~10^8))
line_types = c("dotted", "solid")
point_shapes = c(1,2)

dedup_table_plot <- ggplot(df, aes(x = N, y = Sdt, group = curves, 
  lty = curves, shape = curves))
dedup_table_plot <- dedup_table_plot + 
  theme_bw(base_size = 12) +
  geom_point(size = 1.2, color="red") + 
  geom_smooth(se = FALSE, colour = "black") +
  scale_x_log10(name = "Binomial n with p = 0.5", 
    breaks = trans_breaks("log10", function(x) 10^x),
    labels = trans_format("log10", math_format(10^.x)), limits = c(1, 10e8)) +
  scale_y_log10(name = "Deduplication table size (S)", 
    breaks = c(1, 10, 100, 1e3, 1e4),
    labels = c(expression(10^0), expression(10^1), expression(10^2),
      expression(10^3), expression(10^4)), limits = c(1,1e4)) +
  scale_linetype_manual(values = line_types, labels = labels_legend) +
  scale_shape_manual(values = point_shapes, labels = labels_legend) +
  guides(color = FALSE) +
  theme(legend.position = c(0.2, 0.8), legend.direction="vertical", 
	legend.box = "horizontal", 
	plot.margin = unit(c(0.1, 0.5, 0.1, 0.2), "cm")) +
  theme(legend.text = element_text(size = 8), legend.key.size = unit(3, "line"), 
	legend.key.height = unit(0.6, "line")) +
  theme(legend.title = element_blank())

ggsave("images/binomial/dedup_table_variations_n.pdf", plot = dedup_table_plot, 
  width = 6, height = 5, dpi = 300, units = "in", device = 'pdf')

ggsave("images/binomial/dedup_table_variations_n.png", plot = dedup_table_plot, 
  width = 6, height = 5, dpi = 300, units = "in", device = 'png')


# plot dedup table vs p of binomial distribution

# input column conventions
# columns: DedupType,N,Probability,Nblocks,Sdt
# DedupType - classic dedup, generalized dedup
# N - n parameter of binomial distribution (n,p)
# Probability - p parameter of binomial distribution (n,p)
# Nblocks - number of input blocks
# Sdt - deduplication table size

df <- read.csv(file = "data/binomial/dedup_table_variations_p.csv", 
  header = TRUE, sep = ",")

cols <- c("DedupType", "Nblocks")
df$curves <- do.call(paste, c(df[cols], sep = ","))

labels_legend = c(bquote("CD, N = "~10^8), bquote("GD with GR, N = "~10^8))
line_types = c("dotted", "solid")
point_shapes = c(1, 2)

dedup_table_plot <- ggplot(df, aes(x = Probability, y = Sdt, group = curves, 
  lty = curves, shape = curves))
dedup_table_plot <- dedup_table_plot + 
  theme_bw(base_size = 12) +
  geom_point(size = 1.2, color="red") + 
#  geom_smooth(se = FALSE, colour = "black") +
  geom_line(size = 1) + 
  scale_x_log10(name = "Binomial p with n = 1000", limits = c(0.05, 0.95))  +
  scale_y_log10(name = "Deduplication table size (S)", 
    breaks = c(1, 10, 100, 200),
    labels = c(expression(10^0), expression(10^1), expression(10^2),
      expression(200)), limits = c(1, 200))  +
  scale_linetype_manual(values = line_types, labels = labels_legend) +
  scale_shape_manual(values = point_shapes, labels = labels_legend) +
  guides(color = FALSE) +
  theme(legend.position = c(0.2, 0.6), legend.direction="vertical", 
		legend.box = "horizontal", 
        plot.margin = unit(c(0.1, 0.5, 0.1, 0.2), "cm")) +
  theme(legend.text = element_text(size = 8), legend.key.size = unit(3, "line"), 
		legend.key.height = unit(0.6, "line")) +
  theme(legend.title = element_blank())

ggsave("images/binomial/dedup_table_variations_p.pdf", plot = dedup_table_plot, 
  width = 6, height = 5, dpi = 300, units = "in", device = 'pdf')

ggsave("images/binomial/dedup_table_variations_p.png", plot = dedup_table_plot, 
       width = 6, height = 5, dpi = 300, units = "in", device = 'png')

