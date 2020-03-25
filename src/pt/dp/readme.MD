The directory name **dp** is a shorthand for **data port**.This directory contains all the classes related to sources and sinks of data.    

#### sources
The sources shall be used to provide input to a deduplication pipeline. The sources of data can be any of the following:
- standard C++ random generators
- GMP block generators
- files
- network services
- interface to storage manager or S3 API

Some sources like random generators can go on without an end. However, file and network data sources may provide only finite amount of data. Thus each source must specify when the end of input condition is satisfied. The stop condition must emulate different input generation conditions.


#### sinks
The sinks take away data from the deduplication pipeline to next module which is typically the storage module. The sinks of data can be any of the following:
- files 
- network services

