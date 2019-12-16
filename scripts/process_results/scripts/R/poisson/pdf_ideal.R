# script to plot probability density function for ideal case
# lambda parameter of poisson distribution: 1, 10
# transformations - native poisson, classical, GD with GR 1-byte deviation
# doesn't require any input csv file

library(methods)
library(dplyr, warn.conflicts = FALSE)
library(ggplot2)
library(scales)
library(reshape2)

# number of bases to plot
bmax = 40
Block = seq(1:bmax) #a vector of bases
k = 8 #size of deviation in bits for GD with GR
max = (bmax)*2^k - 1
lambda = c(1, 10)

Probability <- cbind(dpois(seq(1:max), lambda[1]),
  dpois(seq(1:max), lambda[2]))
#classic deduplication
Probability_CD <- cbind(sort(Probability[,1], decreasing = TRUE),
  sort(Probability[,2], decreasing = TRUE))

#generalized deduplication
Probability_base <- cbind(rep(0,bmax), rep(0,bmax))

for (column in c(1, 2)) {
  for (b in seq(0, bmax-1, by = 1)) {
    sum = 0
    for (h in seq(b*2^k, (b+1)*2^k-1, by = 1))
      sum = sum + exp(-lambda[column])*lambda[column]^h / factorial(h)

    if (is.nan(sum))
      sum = 0
    Probability_base[b+1,column] = sum
  }
}
Probability_base <- cbind(sort(Probability_base[,1], decreasing = TRUE),
  sort(Probability_base[,2], decreasing = TRUE))

df <- data.frame(Block = seq(1:bmax), 
  Probability[1:bmax,1], Probability[1:bmax,2], 
  Probability_CD[1:bmax,1], Probability_CD[1:bmax,2], 
  Probability_base[1:bmax,1], Probability_base[1:bmax,2])
colnames(df) <- c("Block", 
  "Native, lambda = 1", "Native, lambda = 10",  
  "CD, lambda = 1", "CD, lambda = 10",  
  "GD with GR, lambda = 1", "GD with GR, lambda = 10")

df <- melt(df, id.vars="Block", value.name = "Probability", 
  variable.name = 'DedupType')
df <- df %>% filter(df$Probability != 0)

labels_legend = c(bquote("Native, poisson with "*lambda*" = 1"), 
  bquote("Native, poisson with "*lambda*" = 10"), 
  bquote("CD, poisson with "*lambda*" = 1"), 
  bquote("CD, poisson with "*lambda*" = 10"),
  bquote("GD with GR, poisson with "*lambda*" = 1"), 
  bquote("GD with GR, poisson with "*lambda*" = 10"))
line_types = c("dotted", "dotted", "dotdash", "dotdash", "solid", "solid")
point_shapes = c(1, 2, 1, 2, 1, 2)

pdf_plot <- ggplot(df, aes(x = Block, y = Probability, group = DedupType, 
  lty = DedupType, shape = DedupType))
pdf_plot <- pdf_plot + 
  theme_bw(base_size = 12) +
  geom_point(size = 1.2, color = "red") + 
  geom_smooth(se = FALSE, colour = "black") +
  annotate("rect", xmin = 0.8, xmax = 1.2, ymin = 0.95, ymax = 1.05) +
  scale_x_continuous(name = "Chunk number", breaks = c(1, 10, 20, 30, 40, 50), 
    limits = c(1, 50)) +
  scale_y_log10(name = "Probability", 
    breaks = trans_breaks("log10", function(x) 10^x),
    labels = trans_format("log10", math_format(10^.x)), 
    limits = c(1e-7, 1.2)) +
  scale_linetype_manual(values = line_types, labels = labels_legend) +
  scale_shape_manual(values = point_shapes, labels = labels_legend) +
  guides(color = FALSE) +
  theme(legend.position = c(0.67,0.83), legend.direction = "vertical", 
    legend.box = "horizontal", 
    plot.margin = unit(c(0.1, 0.5, 0.1, 0.2), "cm")) +
  theme(legend.text = element_text(size = 12), 
    legend.key.size = unit(3, "line"), 
	legend.key.height = unit(0.6, "line")) +
  theme(legend.title = element_blank()) +
  annotate("text", x = 6, y = 1, label = "GD with GR")

ggsave("images/poisson/pdf_ideal.pdf", plot = pdf_plot, 
       width = 6, height = 5, dpi = 300, units = "in", device = 'pdf')

ggsave("images/poisson/pdf_ideal.png", plot = pdf_plot, 
       width = 6, height = 5, dpi = 300, units = "in", device = 'png')

