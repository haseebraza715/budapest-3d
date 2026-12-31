# Viewer tests

From the repository root, run the offline checks with Python.

```sh
python3 -B -m unittest discover -s tests -v
```

## Optional browser smoke test

Use Node.js 22 or newer, npm and an installed Google Chrome with WebGPU or WebGL 2 available in headless mode. The viewer itself needs no Node packages.

Start the server in one terminal.

```sh
python3 -B run.py --port 8000
```

Open a second terminal in the repository root. Install the test dependency once, then run the test. If you change ports, use the same number in both commands that specify a port.

```sh
npm install --no-save --package-lock=false playwright-core
node tests/browser.cjs 8000
```

Chrome plays the film muted, pauses and seeks to the Grand Stairway at eight seconds. The test checks the recorded camera pose, waits for the first live frame indoors and at Chain Bridge, then returns to the paused film. It opens the comparison from the film and decodes all 21 pairs across seven builds and three angles.

The test blocks external page requests and fails on those requests, HTTP errors or uncaught page exceptions. Image quality and frame rate need separate checks. Press **Ctrl+C** in the server terminal when finished.
