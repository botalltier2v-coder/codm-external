
#!/system/bin/sh

# Get the directory where the script file is located as the project directory
PROJECT_DIR=$(dirname "$(readlink -f "$0")")

# Define the output directory
OUTPUT_DIR="/storage/emulated/0/"

# Create the output directory if it does not exist
mkdir -p "$OUTPUT_DIR"

# Enter the project directory
cd "$PROJECT_DIR"

# Execute the ndk-build command
NDK_BUILD_PATH="/data/data/com.idragoncheats.studiopro/no_backup/ndksupport-1710240003/android-ndk-aide/ndk-build"
$NDK_BUILD_PATH

# Check if ndk-build is successfully executed
if [ $? -eq 0 ]; then
    echo "success."

    # Defines the path to the libs directory
    LIBS_DIR="$PROJECT_DIR/libs"

    # Check if the libs directory exists
    if [ -d "$LIBS_DIR" ]; then
        # Enter the libs directory
        cd "$LIBS_DIR"

        # Find all files in the libs directory and move them to the output directory
        find . -type f -exec mv {} "$OUTPUT_DIR" \;

        # Set the permissions of the output directory to 777
        chmod -R 777 "$OUTPUT_DIR"

        # Prints a success message and output directory path
        echo "The 777 permission has been successfully granted and moved to the specified path"
echo "The output directory path is: $OUTPUT_DIR"
    else
        echo "libs directory not found."
    fi
else
    echo "ndk-build failed"
fi