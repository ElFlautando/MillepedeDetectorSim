# MillepedeDetectorSim

## Goal
Simulates muon tracks and measurements for a vertical tracking detector. Two detector models are available which implement different misalignment relations.

Generated measurements can forwarded to second program, which uses Millepede-II for fitting and produce the values of the misalignment parameters.

## Usage

### Data generation:

Creating a new config

```bash
app_datagen -create-default-json [OPTIONAL NAME]
```

For generating data using a configfile:

```bash
app_datagen -c [NAME]
```

### Fitting:

For fitting the same config must be provided and the directory containing the previously generated data

```bash
app_millepede -c [CONFIG_NAME] -d [DIRECTORY]
```








## Requirements

- Compilers:
  - gcc: >= 15
- CMake
- Conan


## Download

To download the project:

```bash
git clone https://gitlab.ikp.uni-koeln.de/lflando/millepededetectorsim
```


