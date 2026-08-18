# GNSS Project

This project aims to provide a solution for parsing GNSS (Global Navigation Satellite System) data, suitable for various navigation and positioning applications.

## Features

- Supports reading GNSS data via serial communication.
- Capable of parsing common GNSS data formats, such as GGA in NMEA.
- Provides basic interfaces to extend support for additional GNSS data formats.
- Written in C++ to ensure high performance and cross-platform compatibility.

## Installation

Before using this project, please ensure you have installed the following dependencies:

- CMake
- Serial communication library (this project includes the submodule `serial`)
- NMEA_GPS_parse related libraries

The installation steps are roughly as follows:

1. Clone this repository to your local machine:
   ```bash
   git clone https://gitee.com/cxjiuxiaoxiaotiancai/gnss
   ```
2. Enter the project directory and create a build directory:
   ```bash
   cd gnss
   mkdir build
   ```
3. Run CMake:
   ```bash
   cmake ..
   ```
4. Compile the project:
   ```bash
   make
   ```

## Usage

`parme_gnss.cpp` is the main program entry point. It communicates with the GNSS device via serial port and reads GNSS data. A serial port must be specified as a parameter when running the program, for example:
```bash
./PARE_GNSS /dev/ttyUSB0
```

## Contribution

We welcome contributions and improvements. If you are interested in contributing to the project, please ensure you follow our coding standards and submit a pull request for code review.

## License

This project uses an open-source license. Please refer to the [LICENSE](LICENSE) file for details.

## Contact

If you have any questions or suggestions, please contact the project maintainer. We are happy to hear from you.

## Authors

For information about the main authors and maintainers of the project, please refer to the [AUTHORS](AUTHORS) file.

## Acknowledgments

Special thanks to all developers who have provided support and contributions to this project.

Please note that the detailed content of this README.md is based on an analysis of the code structure and files. Specific usage instructions and API details may require further reference to the source code and documentation.