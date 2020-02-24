
### Instructions to generate the UML diagrams: ###

To create the diagrams from text files, download the plantuml.jar file run the following.    
`cd uml`    
`java -jar plantuml.jar uml/filename.txt`    
This command will create the UML files as png images.    

If you want the images with high-quality do the following.    
`java -jar plantuml.jar -tsvg uml/filename.txt`    
This command will create the UML files as svg images.    

If you have **inkscape** program installed on your computer, you can also convert the svg images to pdf images using the following command.    
```
for file in `ls uml/*.svg`   
do
  name=$(basename -s.svg $file)
  inkscape "$file" --export-pdf="uml/$name.pdf"  
done
```
