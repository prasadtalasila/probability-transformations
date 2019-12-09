# script to plot CG for three different probability distributions of the input blocks 
# input data models - binomial, geometric and uniform probability distributions

library(methods)
library(dplyr)
library(ggplot2)
library(scales)
library(reshape2)

#DedupType = "Native"
#Input = "binomial with (n,p) = (100,0.1) and (50,0.5)"
#run for 40 bases => max = (39+1)2^8 - 1 = 10239
bmax = 40
max = (bmax)*2^8 - 1
n <- c(50, 100)
prob <- c(0.5, 0.1)
Probability <- cbind(dbinom(seq(1:max), size = n[1], prob = prob[1]),
					 dbinom(seq(1:max), size = n[2], prob = prob[2]))

#classic deduplication
Probability_CD <- cbind(sort(Probability[,1], decreasing = TRUE),
					    sort(Probability[,2], decreasing = TRUE))

#generalized deduplication
Probability_base <- cbind(rep(0,bmax), rep(0,bmax))
k = 8 #size of deviation in bits
Block = seq(1:bmax)
Probability_base <- cbind(rep(0,bmax), rep(0,bmax))

for (column in c(1, 2)) {
  for (b in seq(0, bmax-1, by = 1)) {
    sum = 0
    for (h in seq(b*2^k, (b+1)*2^k-1, by = 1)) {
	  if (h > n[column])
		break
      sum = sum + choose(n[column],h)*((prob[column])^h)*((1-prob[column])^(n[column]-h))
	}
    if (is.nan(sum))
      sum = 0
    Probability_base[b+1,column] = sum
  }
}

df <- data.frame(Block = seq(1:bmax), 
				 Probability[1:bmax,1], Probability[1:bmax,2], 
				 Probability_CD[1:bmax,1], Probability_CD[1:bmax,2], 
				 Probability_base[1:bmax,1], Probability_base[1:bmax,2])
colnames(df) <- c("Block", 
				  "Native, binomial with n = 50 and p = 0.5", 
				  "Native, binomial with n = 100 and p = 0.1", 
				  "CD, binomial with n = 50 and p = 0.5", 
				  "CD, binomial with n = 100 and p = 0.1", 
				  "GD with GR, binomial with n = 50 and p = 0.5", 
				  "GD with GR, binomial with n = 100 and p = 0.1")

df <- melt(df, id.vars="Block", value.name = "Probability", 
		   variable.name = 'DedupType')
df <- df %>% filter(df$Probability != 0)

labels_legend=c(bquote("Native, binomial with n = 50 and p = 0.5"), 
                bquote("Native, binomial with n = 100 and p = 0.1"), 
				bquote("CD, binomial with n = 50 and p = 0.5"), 
                bquote("CD, binomial with n = 100 and p = 0.1"), 
                bquote("GD with GR, binomial with n = 50 and p = 0.5"),
                bquote("GD with GR, binomial with n = 100 and p = 0.1"))
line_types=c("dotted", "dotted", "dashed", "dashed", "solid", "solid")
point_shapes=c(1,2,1,2,1,2)

pdf_plot <- ggplot(df, aes(x = Block, y = Probability, group = DedupType, lty = DedupType, shape = DedupType))
pdf_plot <- pdf_plot + 
  theme_bw(base_size = 10) +
  geom_line(size=1) + 
  annotate("rect", xmin = 0.8, xmax = 1.2, ymin = 0.95, ymax = 1.05) +
  geom_point(size = 1.2, color="red") + 
  scale_x_continuous(name = "Most frequent chunks", limits = c(0,40))  +
  scale_y_log10(name = "Probability", 
                breaks = trans_breaks("log10", function(x) 10^x),
                labels = trans_format("log10", math_format(10^.x)), limits = c(1e-4,1.2))  +
  scale_linetype_manual(values=line_types, labels = labels_legend) +
  scale_shape_manual(values = point_shapes, labels = labels_legend) +
  theme(legend.position = c(0.65,0.85), legend.direction="vertical", legend.box = "horizontal", 
        plot.margin = unit(c(0.1,0.5,0.1,0.2), "cm")) +
  guides(color=FALSE) +
  theme(legend.text=element_text(size=8), legend.key.size = unit(3, "line"), 
		legend.key.height = unit(0.6, "line")) +
  theme(legend.title=element_blank()) +
  annotate("text", x = 6, y = 1, label = "GD with GR")

ggsave("images/binomial/pdf_ideal.pdf", plot = pdf_plot, 
       width = 6, height = 5, dpi = 300, units = "in", 
       device='pdf')


ggsave("images/binomial/pdf_ideal.png", plot = pdf_plot, 
       width = 6, height = 5, dpi = 300, units = "in", 
       device='png')

