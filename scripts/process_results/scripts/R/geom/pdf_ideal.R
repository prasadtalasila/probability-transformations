# script to plot CG for three different probability distributions of the input blocks 
# input data models - binomial, geometric and uniform probability distributions

library(methods)
library(dplyr, warn.conflicts = FALSE)
library(ggplot2)
library(scales)
library(reshape2)

#DedupType = "Native"
#Input = "geometric with lambda = 10"
#run for 40 bases => max = (39+1)2^8 - 1 = 10239
bmax = 100
max = (bmax)*2^8 - 1
Probability <- dgeom(seq(1:max), prob = 10^-5)
#df_native <- data.frame(DedupType, Input, Block, Probability)

#classic deduplication same as native probability

#generalized deduplication
Probability_base <- rep(0,bmax)
k = 8 #size of deviation in bits
Block = seq(1:bmax)
prob = 10^-5

for (b in seq(0, bmax-1, by = 1)) {
  Probability_base[b+1] = ((1-prob)^((b*(2^k))-1))*(1-(1-prob)^(2^k))
  #print(Probability_base[b+1])
}
Probability_base <- sort(Probability_base, decreasing = TRUE)


df <- data.frame(Block = seq(1:bmax), 
				 Probability[1:bmax],
				 Probability_base[1:bmax])
colnames(df) <- c("Block", 
				  "Native, p = "~10^-5,
				  "GD with GR, p = "~10^-5)

df <- melt(df, id.vars="Block", value.name = "Probability", 
		   variable.name = 'DedupType')
df <- df %>% filter(df$Probability != 0)

labels_legend=c(bquote("Native, geometric with p ="~10^-5), 
				bquote("GD with GR, geometric with p ="~10^-5))
line_types=c("dotted", "solid")
point_shapes=c(1,2)

pdf_plot <- ggplot(df, aes(x = Block, y = Probability, group = DedupType, lty = DedupType, shape = DedupType))
pdf_plot <- pdf_plot + 
  theme_bw(base_size = 12) +
  geom_point(size = 1.2, color="red") + 
  geom_smooth(se=FALSE, colour="black") +
  scale_x_continuous(name = "Chunk number", breaks = c(1,10,28,50,100), limits = c(1,100))  +
  scale_y_log10(name = "Probability", 
                breaks = trans_breaks("log10", function(x) 10^x),
                labels = trans_format("log10", math_format(10^.x)), limits = c(1e-7,1.2))  +
  scale_linetype_manual(values=line_types, labels = labels_legend) +
  scale_shape_manual(values = point_shapes, labels = labels_legend) +
  theme(legend.position = c(0.6,0.83), legend.direction="vertical", legend.box = "horizontal", 
        plot.margin = unit(c(0.1,0.5,0.1,0.2), "cm")) +
  guides(color=FALSE) +
  theme(legend.text=element_text(size=12), legend.key.size = unit(3, "line"), 
		legend.key.height = unit(0.6, "line")) +
  theme(legend.title=element_blank())

ggsave("images/geom/pdf_ideal.pdf", plot = pdf_plot, 
       width = 6, height = 5, dpi = 300, units = "in", 
       device='pdf')

ggsave("images/geom/pdf_ideal.png", plot = pdf_plot, 
       width = 6, height = 5, dpi = 300, units = "in", 
       device='png')

