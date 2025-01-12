# Gruppo 10 - Chess

Members:

* Paolo Aquino
* Alex Petralli

## Usage

In order to use this application follow these instructions:

#### Scene ovo

Add your scene in the scene folder, it will be copied then on `Debug or Release for Linux and Windows usage`

#### Windows
Open: `baseline.sln`
Right click on: `Solution 'baseline' (2 of 2 projects)`
Left click on: `Properties`
On `Common Properties > Configure Startup Projects` select `Single startup project:` then on the dropdown menu select `client`
Click on `Apply` and `OK`

Select `Debug` or `Release` and run the program

This will generates the .exe application on ` demo > windowsx64 > Debug/Release > Chess.exe` 

Execute `Chess.exe` 

#### Linux

Open: `linux_baseline.workspace` on Code::Blocks IDE

Select `Debug` or `Release`

Clean and build the `engine` project
Clean and build the `client` project

Go to: ` demo > linux > debug/release `

And execute the the following command `./Chess` from a terminal. 
