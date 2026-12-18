# Application setup and usage

## Build the project

Before building, update the path to your RapidJSON installation in `CMakeLists.txt`.

```bash
mkdir build
cd build
cmake .. -DCMAKE_PREFIX_PATH=~/OpenCV/build
cmake --build .
```

## Run the application

After building the project:

1. Start the server in a separate terminal window:

   ```bash
   ./server
   ```

2. Update the required settings in `ParameterValues.txt`.
3. Resize the input images so that each table cell spans about 400–500 pixels. For example, for a table with three columns, you can use an image width of 1,500 pixels.
4. Start the client:

   ```bash
   ./client
   ```

## Parameters

The `app` setting selects the application mode:

- `console` — command-line interface
- `gui` — graphical user interface

## Push changes to the repository

From the `pz` project directory, run the commands below. Replace `<files>` with the paths of the files you want to commit.

```bash
rm -rf build
git status
git add <files>
git commit -m "commit message"
git push
```

## Pull updates from the repository

```bash
git pull
```

## Test images

### First image test

![First image test](img/r1.png)

### Second image test

![Second image test](img/r2.png)

### Image used for testing

![Image used for testing](img/r3.png)
