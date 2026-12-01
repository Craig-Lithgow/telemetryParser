# telemetryParser
A C++ project exploring concurrent programming and performance optimisations.

## Purpose
This project was developed to practise C++ and explore the implementation of concurrent programming.

The application reads, validates and categorises simulated sensor telemetry from CSV files, supporting temperature, speed and pressure readings.

### Development process

An iterative design approach was taken as I learned more techniques relevant to the project.

- First iteration was a sequential parser reading from three small csv files.
- Parsing and storage responsibilities were separated, using dependency injection to provide the parser with access to storage.
- Multithreading was introduced to simultaneously parse multiple CSV files, using a mutex to prevent race conditions when modifying a shared storage.

- Second iteration added threads to simultaneously parse csv files using mutex to prevent race conditions when modifying a shared storage space.

### Optimisations
Once a threaded implementation was working, further optimizations were made to further improve processing performance.

Tested on a larger set of 300,000 entries across three csv files, measurable improvements were made through batch insertion and move semantics.

| Implementation    | Average Performance Concurrent (ms) | Average Performance Sequential (ms)   |  
| -------- | ------- |-----------|
| Individual insertion  | 129.31 ms    |   180.39|
| Batch insertion| 96.59 ms|   203.84|
| Move Semantics| 79.32 ms   |   187.07|

These results are specific to my machine and dataset and may additionally be influenced by file caching and execution order which may influence results.


### Testing

The application was tested for:
- Missing and malformed CSV values.
- Large datasets with 300,000 entries.
- Multiple files containing the same sensor type.
- Confirming number of entries matches parsed entries.
  
## Future Improvements
- Introduce unit testing and integration testing.
- Expand validation of CSV files.
- Evaluate performance across different dataset sizes.
- Introduce a threadpool to improve scalability when processing a larger number of CSV files.
