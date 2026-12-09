# Servo Deck
The servo deck is a simple one screen three button "steam deck" like device. The embedded software is writting using the arduino framework and diplay libraries.  The companion app that listens for commands and sends configuration data is a simple CLI python script.

# Operation
1. Connect the strem deck to a computer running the companion app using a USB cable that has a data connection.
2. Press a button to trigger the assoicated action
3. Long press a button to change pages

# Configuration
The servo deck is configured using a json file that gets sent to the unit when the companion app is launched.  In order for the configuration to take effect the unit needs to be restarted.

## Number of pages
`num_pages` is the number of screens to be cycled though. The maximum is 4.
ex: `"num_pages": 2`

## Serial Port
`comm_port` tells the companion app what desktop serial port the servo deck is connected to.
ex: `"comm_port": "COM5"`

## Pages
`pages` is an array of up to four page configurations that points to the images, button text, and corresponding commands.

### Image
`image` is the name of the header file for the image. More on creating the header files below

### Button Text
`left_button`, `center_button`, `right_button` is the text shown for the button on the servo deck

### Commands
`left_cmd`, `center_cmd`, `right_cmd` is the windows command promt command run when the button is pressed.
#### Command options
1. Key press injection denoted as \<key\>
2. Windows CMD command denoted without carrots

### Pages Example
The following as an example with cat pictures

```
"pages": [
    {
      "image": "herc_picture.h",
      "left_button": "Feed",
      "center_button": "Hercules",
      "right_button": "Pet",
      "left_cmd": "echo \"Feed  Hercules\"",
      "center_cmd": "echo \"Cat!\"",
      "right_cmd": "echo \"Pet Hercules\""
    },
    {
      "image": "eli_picture.h",
      "left_button": "Feed",
      "center_button": "Eli",
      "right_button": "Pet",
      "left_cmd": "echo \"Feed Eli\"",
      "center_cmd": "echo \"Cat!\"",
      "right_cmd": "echo \"Pet Eli\""
    }
  ]
  ```

# Perpare Images
Image files can be converted to arrays using the tool here:
https://notisrac.github.io/FileToCArray/
To use this tool:
  1. Drag and drop file on "Browse..." button
  2. Tick box "Treat as binary"
  3. Click "Convert"
  4. Click "Save as file" and move the header file the `desktop` folder

  # PCB Schematic
  ![Servo Deck PCB Schematitc](./resources/schematic.png)

  ## Expansion
  While the servo deck only had one screen and three buttons the PCB supports six addition external screens and buttons.  Any screen the supports TFT over SPI should work but the existing screen is a GC9A01 that runs on 3.3v.  A barrel jack is also provided to power the additional screens.  There is no power conditioning on the barrel jack so it needs to provide the right voltage (likly 3.3v) for the additional screens. The barrel jack power is not connected to the 3.3v line provided by the pi pico.

  # Build Environment
  The software is build to run on the attached pi pico using the arduino framework via the platform.io VS Code extention.  The screen software is built on the TFT library and the adafruit display drivers.

  ## Required Tools
  1. VS Code
  2. PlatformIO extention
  3. Git

  ## Getting Started with Development
  1. Install the PlatformIO IDE VS Code extention
  2. Open the PlatformIO extention and click Open from the Quick Actions
  3. From the PIO Home tab click Open Project again
  4. Navigate to the servo_deck folder from git and open it
  5. Allow any requied extentions to install
  6. A restart may be required after this step
  7. You should now be able to build/load code

  # Software Structure

  ## main.cpp
  Main program initialization and periodic procecsing

  ## dscrt.cpp
  Button processing for debounce, edge detection, and long press detection

  ## nonvol.cpp
  Configuration and image storeage procecssing.  The pi pico stores nonvol data in memory mapped flash with limited write cycles.  The companion app sends the config every time it is launched but the embedded code will check to see if the data is different and only store it if something has changed to preven unneeded writes. The flash is memory mapped after the RAM so the write and read address are offset from each other by `XIP_BASE`.  The `WRITE_ENABLED` option can be set to false in the program code to prevent writing duringg development.

  ## screen.cpp
  The screens use the TFT and adafruit GFX libraries.  The screen is designed to show a full screen image, blank out the bottom portion, and show the button lables over the blanked out section. There is also a function `screen_show_msg` that can be used to print a diagnostic message to the middle of the screen in red.

  ## serial.cpp
  The servo deck communicates with the PC using a normal UART comm port at `115200` baud. The messages used a head type similar to inst but without a sub ID.  The header is followed by whatever data is being sent.  The message IDs are defined in `serial.h`.  This must match the message IDs defined in `servo_deck_companion_app.py`.

  ```
  typedef struct
    {
    serial_msg_id_t32   id;         /* message ID                   */
    uint32_t            size;       /* message size                 */
    } serial_msg_hdr_t;
  ```