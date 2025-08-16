
# Simple Pendulum Simulation

This project simulates the motion of a simple pendulum, providing both a C++ implementation and a Python demo. It includes a sample video output and instructions for generating a GIF from the simulation.

## Features
- Simulates simple pendulum motion
- C++ implementation (`pendulum.cpp`)
- Python demo script (`demo.py`)
- Python extension module (`pendulum.cpython-310-x86_64-linux-gnu.so`)
- Example output video (`pendulum.mp4`)
- Makefile for build and run automation

## Files
- `pendulum.cpp`: C++ source code for the simulation
- `demo.py`: Python script for running and visualizing the simulation
- `requirements.txt`: Python dependencies
- `Makefile`: Build and run commands for the project

## Getting Started

### Prerequisites
- Python 3.10+
- C++ compiler (e.g., g++)
- FFmpeg (for video/GIF conversion)

## Setup & Usage

This project uses a `Makefile` to automate setup and running:

1. **Install dependencies and set up the Python virtual environment:**

	```bash
	make install
	```

2. **Run the simulation and Python demo:**

	```bash
	make run
	```
	> This will automatically build the C++ extension if it hasn't been built yet.

3. **Convert the simulation video to a 30-second GIF at 2.17x speed:**

	```bash
	ffmpeg -i pendulum.mp4 -filter:v "setpts=0.462*PTS" -r 15 -t 30 pendulum_fast.mp4 && ffmpeg -i pendulum_fast.mp4 -vf "fps=15,scale=480:-1:flags=lanczos" -t 30 pendulum.gif
	```

4. **Clean up build artifacts and the virtual environment:**

	```bash
	make clean
	```

## Output

The simulation output can be visualized as a video below or through the Python script's visualization:

<p align="center">
	<img src="pendulum.gif" alt="Simple pendulum simulation" width="480" />
</p>

## License
This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.
