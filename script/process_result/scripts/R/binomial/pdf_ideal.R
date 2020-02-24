# script to plot probability density function for ideal case
# both n and p parameters of binomial distribution are varied
# transformations - native binomial, classical, GD with GR 1-byte deviation
# doesn't require any input csv file

library(methods)
library(dplyr, warn.conflicts = FALSE)
library(ggplot2)
library(scales)
library(reshape2)


###### a function to generate pdf of classic and generalized deduplications
gen.prob <- function(Probability, bmax, max, n, prob) {
  # pdf of classic deduplication
  Probability_CD <- cbind(sort(Probability[,1], decreasing = TRUE),
    sort(Probability[,2], decreasing = TRUE))

  # pdf of generalized deduplication
  # need a matrix of max elements to construct the dataframe even though
  # only bmax elements are needed
  Probability_base <- cbind(rep(0,max), rep(0,max))

  for (column in c(1, 2)) {
    for (b in seq(0, bmax-1, by = 1)) {
      sum = 0
      for (h in seq(b*2^k, (b+1)*2^k-1, by = 1)) {
	    if (h > n[column])
		  break
        sum = sum + Probability[h+1,column]
	  }
      if (is.nan(sum))
        sum = 0
      Probability_base[b+1,column] = sum
    }
  }
  Probability_base <- cbind(sort(Probability_base[,1], decreasing = TRUE),
    sort(Probability_base[,2], decreasing = TRUE))

  return(list(Probability_CD = Probability_CD, 
    Probability_base = Probability_base))
}



# number of bases to plot
bmax = 300
Block = seq(1:bmax) #a vector of bases
k = 8 #size of deviation in bits for GD with GR
max = (bmax)*2^k - 1

######################
# generate first pdf_ideal plot for (n,p) = (1000,0.1) and (10000,0.5)
n <- c(1000, 10000)
prob <- c(0.5, 0.1)
# pdf of native binomial
Probability <- cbind(dbinom(seq(1:max), size = n[1], prob = prob[1]),
  dbinom(seq(1:max), size = n[2], prob = prob[2]))

df <- data.frame(Block = seq(1:max), Probability[1:max,1], Probability[1:max,2])
colnames(df) <- c("Block", 
  "Native, binomial with n = 1000 and p = 0.5", 
  "Native, binomial with n = 10000 and p = 0.1")

df <- melt(df, id.vars = "Block", value.name = "Probability", 
  variable.name = 'DedupType')
# remove entries with zero probability to avoid warnings later
df <- df %>% filter(df$Probability != 0)	

labels_legend = c(bquote("Native, Binomial with (n,p) = ("~10^3~", 0.5)"), 
  bquote("Native, Binomial with (n,p) = ("~10^4~", 0.1)"))
line_types = c("dotted", "solid")

pdf_plot <- ggplot(df, aes(x = Block, y = Probability, group = DedupType, 
  lty = DedupType, shape = DedupType))
pdf_plot <- pdf_plot + 
  theme_bw(base_size = 12) +
  geom_line(size = 1) + 
  scale_x_continuous(name = "Chunk number", breaks = c(1, 500, 1000, 1200), 
    limits = c(1, 1200)) +
  scale_y_log10(name = "Probability", 
    breaks = trans_breaks("log10", function(x) 10^x),
    labels = trans_format("log10", math_format(10^.x)), 
    limits = c(1e-4, 1.2)) +
  scale_linetype_manual(values = line_types, labels = labels_legend) +
  guides(color = FALSE) +
  theme(legend.position = c(0.4, 0.83), legend.direction = "vertical", 
    legend.box = "horizontal", 
    plot.margin = unit(c(0.1,0.5,0.1,0.2), "cm")) +
  theme(legend.text = element_text(size = 12), 
    legend.key.size = unit(3, "line"), legend.key.height = unit(0.6, "line")) +
  theme(legend.title = element_blank())

ggsave("images/binomial/pdf_native.pdf", plot = pdf_plot, 
  width = 6, height = 5, dpi = 300, units = "in", device = 'pdf')

ggsave("images/binomial/pdf_native.png", plot = pdf_plot, 
  width = 6, height = 5, dpi = 300, units = "in", device = 'png')

res <- gen.prob(Probability, bmax, max, n, prob)
df <- data.frame(Block = seq(1:max), 
  res$Probability_CD[1:max,1], res$Probability_CD[1:max,2], 
  res$Probability_base[1:max,1], res$Probability_base[1:max,2])
colnames(df) <- c("Block", 
  "CD, binomial with n = "~10^3~" and p = 0.5", 
  "CD, binomial with n = "~10^4~" and p = 0.1", 
  "GD with GR, binomial with n = "~10^3~" and p = 0.5", 
  "GD with GR, binomial with n = "~10^4~" and p = 0.1")

df <- melt(df, id.vars = "Block", value.name = "Probability", 
  variable.name = 'DedupType')
df <- df %>% filter(df$Probability != 0)

labels_legend = c(bquote("CD, binomial with (n,p) = ("~10^3~", 0.5)"), 
  bquote("CD, binomial with (n,p) = ("~10^4~", 0.1)"), 
  bquote("GD with GR, binomial with (n,p) = ("~10^3~", 0.5)"),
  bquote("GD with GR, binomial with (n,p) = ("~10^4~", 0.1)"))
line_types = c("dotted", "dotted", "solid", "solid")
point_shapes = c(1, 2, 1, 2)

pdf_plot <- ggplot(df, aes(x = Block, y = Probability, group = DedupType, 
  lty = DedupType, shape = DedupType))
pdf_plot <- pdf_plot + 
  theme_bw(base_size = 12) +
  geom_line(size = 1) + 
  geom_point(size = 1.2, color="red") + 
  scale_x_log10(name = "Chunk number", breaks = c(1, 2, 10, 100, 300, 500), 
    limits = c(1, 500))  +
  scale_y_log10(name = "Probability", 
    breaks = trans_breaks("log10", function(x) 10^x),
    labels = trans_format("log10", math_format(10^.x)), 
    limits = c(1e-6, 1.2)) +
  scale_linetype_manual(values = line_types, labels = labels_legend) +
  scale_shape_manual(values = point_shapes, labels = labels_legend) +
  guides(color = FALSE) +
  theme(legend.position = c(0.58, 0.83), legend.direction="vertical", 
    legend.box = "horizontal", 
	plot.margin = unit(c(0.1, 0.5, 0.1, 0.2), "cm")) +
  theme(legend.text = element_text(size = 12), 
    legend.key.size = unit(3, "line"), 
	legend.key.height = unit(0.6, "line")) +
  theme(legend.title = element_blank())

ggsave("images/binomial/pdf_ideal.pdf", plot = pdf_plot, 
  width = 6, height = 5, dpi = 300, units = "in", device = 'pdf')

ggsave("images/binomial/pdf_ideal.png", plot = pdf_plot, 
  width = 6, height = 5, dpi = 300, units = "in", device = 'png')

######################
# generate second pdf_ideal plot for (n,p) = (50,0.5) and (100,0.1)
n <- c(50, 100)
prob <- c(0.5, 0.1)

# pdf of native binomial
Probability <- cbind(dbinom(seq(1:max), size = n[1], prob = prob[1]),
  dbinom(seq(1:max), size = n[2], prob = prob[2]))

res <- gen.prob(Probability, bmax, max, n, prob)
df <- data.frame(Block = seq(1:max), 
  Probability[1:max,1], Probability[1:max,2], 
  res$Probability_CD[1:max,1], res$Probability_CD[1:max,2], 
  res$Probability_base[1:max,1], res$Probability_base[1:max,2])

colnames(df) <- c("Block", 
  "Native, binomial with n = 50 and p = 0.5", 
  "Native, binomial with n = 100 and p = 0.1",
  "CD, binomial with n = 50 and p = 0.5", 
  "CD, binomial with n = 100 and p = 0.1", 
  "GD with GR, binomial with n = 50 and p = 0.5", 
  "GD with GR, binomial with n = 100 and p = 0.1")

df <- melt(df, id.vars="Block", value.name = "Probability", 
  variable.name = 'DedupType')
# remove entries with zero probability to avoid warnings later
df <- df %>% filter(df$Probability != 0)

labels_legend = c(bquote("Native, Binomial with (n,p) = (50, 0.5)"), 
  bquote("Native, Binomial with (n,p) = (100, 0.1)"),
  bquote("CD, binomial with (n,p) = (50, 0.5)"), 
  bquote("CD, binomial with (n,p) = (100, 0.1)"), 
  bquote("GD with GR, binomial with (n,p) = (50, 0.5)"),
  bquote("GD with GR, binomial with (n,p) = (100, 0.1)"))
line_types = c("dotted", "dotted", "dotdash", "dotdash", "solid", "solid")
point_shapes = c(1, 2, 1, 2, 1, 2)

pdf_plot <- ggplot(df, aes(x = Block, y = Probability, group = DedupType, 
  lty = DedupType, shape = DedupType))
pdf_plot <- pdf_plot + 
  theme_bw(base_size = 12) +
  annotate("rect", xmin = 0.8, xmax = 1.2, ymin = 0.95, ymax = 1.05) +
  annotate("text", x = 5, y = 1, label = "GD with GR") +
  geom_point(size = 1.2, color="red") + 
  geom_smooth(se = FALSE, colour = "black") +
  scale_x_continuous(name = "Chunk number", 
    breaks = c(1, 10, 20, 30, 40), limits = c(1, 40)) +
  scale_y_log10(name = "Probability", 
    breaks = trans_breaks("log10", function(x) 10^x),
    labels = trans_format("log10", math_format(10^.x)), limits = c(1e-4, 10)) +
  scale_linetype_manual(values = line_types, labels = labels_legend) +
  scale_shape_manual(values = point_shapes, labels = labels_legend) +
  guides(color = FALSE) +
  theme(legend.position = c(0.58, 0.83), legend.direction="vertical", 
    legend.box = "horizontal", 
    plot.margin = unit(c(0.1, 0.5, 0.1, 0.2), "cm")) +
  theme(legend.text = element_text(size = 8), legend.key.size = unit(3, "line"), 
	legend.key.height = unit(0.6, "line")) +
  theme(legend.title = element_blank())

ggsave("images/binomial/pdf_ideal2.pdf", plot = pdf_plot, 
  width = 6, height = 5, dpi = 300, units = "in", device = 'pdf')

ggsave("images/binomial/pdf_ideal2.png", plot = pdf_plot, 
  width = 6, height = 5, dpi = 300, units = "in", device = 'png')



