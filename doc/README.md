
### Top-level diagrams ###

**package diagrams**
1. Complete Package diagram (package.txt)
1. **pt** and **pt_impl** only package diagram (pt_package.txt)
1. **paper_results** and **paper_results_impl** only package diagram (pr_package.txt)
1. **paper_results** to **pt** dependency between interfaces (pr_to_pt_package.txt)

**class diagrams**    

1. **distribution** (distribution.txt)
1. **golomb_rice** (gr.txt)
1. **range_experiment** (range_experiment.txt)
1. **calculator** (calculator.txt)
1. **logger** (logger.txt)
1. **deduplication** (deduplication.txt)
1. **gr_wrapper** (gr_wrapper.txt)
1. **gen_size** (gen_size.txt)

**sequence diagrams**
1. **range_experiment.run()** method (re_run.txt)
1. **range_experiment.merge_tables()** method (re_run.txt)
1. **paper_results.dedup.cd.binomial.run()** method (dedup_run.txt):    This sequence diagram is valid for all the deduplication experiments in `paper_results.dedup` namespace.

To create the diagrams from text files, download the plantuml.jar file run the following.    
`cd uml`    
`java -jar plantuml.jar uml/class/*.txt`    
`java -jar plantuml.jar uml/package/*.txt`    
`java -jar plantuml.jar uml/sequence/*.txt`    
This command will create the UML files as png images in uml/ directory.    

If you want the images with high-quality do the following.    
`cd uml`    
`java -jar plantuml.jar -tsvg uml/class/*.txt`    
`java -jar plantuml.jar -tsvg uml/package/*.txt`    
`java -jar plantuml.jar -tsvg uml/sequence/*.txt`    
This command will create the UML files as svg images in uml/ directory.    

If you have **inkscape** program installed on your computer, you can also convert the svg images to pdf images using the following command.    
```
cd uml
for file in `ls class/*.svg`   
do
  name=$(basename -s.svg $file)
  inkscape "$file" --export-pdf="class/$name.pdf"  
done
for file in `ls package/*.svg`
do
  name=$(basename -s.svg $file)
  inkscape "$file" --export-pdf="package/$name.pdf"
done

for file in `ls sequence/*.svg`
do
  name=$(basename -s.svg $file)
  inkscape "$file" --export-pdf="sequence/$name.pdf"
done
```
