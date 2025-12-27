# MMTerm-Win32 Macro System Guide

## Overview

The macro system in MMTerm-Win32 allows you to assign frequently-used commands to function keys for quick execution. Macros are simple text strings that are sent to the MUD server when you press the corresponding function key.

## Function Key Mapping

### Currently Implemented (Basic)
- **F1**: Help (reserved, shows help screen)
- **F2**: Macro 1
- **F3**: Macro 2
- **F4**: Macro 3
- **F5**: Macro 4
- **F6**: Macro 5
- **F7**: Macro 6
- **F8**: Macro 7
- **F9**: Macro 8
- **F10**: Macro 9

### Future Support (Framework Ready)
The code is designed to support up to 38 macros with modifier keys:
- **F1-F10**: Macros 0-9
- **Shift+F1-F10**: Macros 10-19 (not yet implemented in key handler)
- **Ctrl+F1-F10**: Macros 20-29 (not yet implemented in key handler)
- **Alt+F1-F8**: Macros 30-37 (not yet implemented in key handler)

## Macro File Format

Macros are stored in text files named `YOURDB.mac` where YOURDB is your database name.

### File Structure
```
Line 1: F1 (reserved for help)
Line 2: F2 macro
Line 3: F3 macro
Line 4: F4 macro
...
Line 38: Last macro
```

### Example: MAJORMUD.mac
```
(help - F1 reserved)
rest
search
stats
look
north
south
east
west
get all
drop all
i
eq
cast heal me
drink healing
attack
flee
hide
sneak
```

## How Macros Work

### Simple Text Replacement
When you press a function key, MMTerm:
1. Looks up the macro text for that key
2. Sends the text to the server
3. Automatically adds a carriage return (Enter)

### Example
If F2 contains `rest`:
- Press F2
- MMTerm sends: `rest\r`
- Server receives the "rest" command

## Creating Macros

### Method 1: Edit the .mac File Directly

1. Create or edit `YOURDB.mac` in a text editor
2. Put one command per line
3. Save the file
4. Restart MMTerm or reload macros

**Example TESTMUD.mac:**
```
(F1 - help)
rest
search
look
inventory
north
south
east
west
attack goblin
```

### Method 2: Programmatic (Future Enhancement)
The code has support for:
- `SetMacro(index, text)` - Set a macro
- `ClearMacro(index)` - Clear a macro
- `ClearAll()` - Clear all macros

An in-game macro editor could be added to allow setting macros without editing files.

## Macro Commands

Macros can contain **any valid MUD command**. Common examples:

### Navigation
```
north
south
east
west
northeast
northwest
southeast
southwest
up
down
```

### Combat
```
attack
a goblin
cast fireball
flee
hide
```

### Inventory Management
```
get all
drop all
i
eq
inventory
equipment
get sword
wield sword
wear armor
```

### Character Actions
```
rest
sleep
stand
sit
eat bread
drink water
search
look
```

### MajorMUD Specific
```
stats
gang
spells
info
practice
train
deposit 1000
withdraw 500
```

### Multi-word Commands
Macros can contain spaces and full command syntax:
```
cast heal me
get all from corpse
say Hello everyone!
tell Bob I'm on my way
give sword to Bob
```

## Variable Substitution (Advanced)

The macro system has built-in support for variable substitution using `%VARNAME%` syntax.

### Syntax
```
%VARIABLE%
```

### Currently Supported Variables
The framework is in place but variables are not yet populated. Future implementation could include:

- `%PLAYER%` - Your character name
- `%TARGET%` - Current target
- `%HP%` - Current HP
- `%MANA%` - Current mana
- `%MONSTER%` - Last seen monster

### Example Usage (Future)
```
cast heal %PLAYER%
attack %TARGET%
tell %PLAYER% My HP is %HP%
```

### How to Use Variables
Edit your macro file:
```
(F1 - help)
rest
attack %TARGET%
cast heal %PLAYER%
look at %TARGET%
```

*Note: Variable substitution is currently a framework feature. Variables need to be populated in the main loop for this to work.*

## Macro Tips & Best Practices

### 1. One Command Per Macro
Keep macros simple - one command per function key works best:
```
F2: rest
F3: search
F4: look
```

### 2. Use Logical Grouping
Group related commands:
```
F2-F5: Movement (north, south, east, west)
F6-F8: Combat (attack, flee, hide)
F9-F10: Utilities (rest, search)
```

### 3. Most-Used Commands First
Put your most frequently used commands on F2-F5 (easy to reach):
```
F2: rest         (very common)
F3: search       (very common)
F4: look         (very common)
F5: north        (common movement)
```

### 4. Empty Lines
If you don't need all 38 macros, leave lines empty in the file:
```
(F1 - help)
rest
search

look


north
```

### 5. Comments
The first line is reserved for F1 (help), so you can put a comment there:
```
(F1 - help - My MajorMUD macros v1.0)
```

## Testing Your Macros

### Quick Test
1. Create TESTMUD.mac:
   ```
   (help)
   say Testing F2
   say Testing F3
   say Testing F4
   ```

2. Run: `mmterm32.exe TESTMUD`

3. Connect to your MUD

4. Press F2, F3, F4 and verify the messages appear

## Troubleshooting

### Macro Not Working
**Problem**: Pressing function key does nothing

**Solutions**:
- Check that the .mac file exists (YOURDB.mac)
- Verify the file has content on the line for that key
- Remember F1 is reserved for help
- Make sure you're connected to the server

### Wrong Command Sent
**Problem**: Different command than expected

**Solutions**:
- Open YOURDB.mac and check line numbers
- Remember Line 1 = F1, Line 2 = F2, etc.
- Check for extra spaces or characters

### File Not Loading
**Problem**: Macros don't load at startup

**Solutions**:
- Ensure filename matches: `DATABASE.mac`
- Check file is in the same directory as mmterm32.exe
- Verify file permissions (must be readable)

## Advanced: Editing Macros In-Game (Future)

The code has a framework for in-game macro editing. A future enhancement could add:

```
F11 → Options Menu
  1. Automation Settings
  2. Macro Editor  ← New option
  3. Configuration

Macro Editor:
  Select function key: F2
  Current macro: rest
  New macro: _
  [Save] [Cancel]
```

## Macro File Example (Complete)

Here's a complete example for MajorMUD:

```
(F1 reserved for help)
rest
search
stats
look
north
south
east
west
get all
drop all
inventory
equipment
cast heal me
attack
flee
hide
sneak
gang
spells
deposit all
withdraw 1000
say Ready!
practice
train
sell all
buy healing potion
wear all
wield sword
remove armor
drop all
eat bread
drink water
open door
close door
unlock door
lock door
```

## Related Features

### Session Recording (F12)
- Press F12 to start/stop recording
- All commands (including macros) are recorded
- Replay sessions later

### Automation (F11)
- Configure auto-attack, auto-heal, auto-cast
- Automation works together with macros
- Access via F11 options menu

## Summary

- **38 macro slots available** (currently F1-F10 implemented)
- **Simple text commands** sent to server
- **File-based storage** (YOURDB.mac)
- **Automatic carriage return** added
- **Variable substitution** framework ready
- **Easy to edit** in any text editor

For more information, see:
- `GETTING_STARTED.md` - Basic usage
- `TECHNICAL.md` - Implementation details
- `README.md` - Project overview
