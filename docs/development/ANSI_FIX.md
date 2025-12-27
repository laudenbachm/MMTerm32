# ANSI Terminal Type Support - Fixed

## Problem

When connecting to BBS systems, MMTerm32 was failing the ANSI check and servers would default to ASCII-only mode (no colors or formatting).

## Root Cause

The telnet implementation was not properly responding to terminal type negotiation. When a BBS asked "What terminal are you?", MMTerm32 would respond "I don't support that" instead of "I'm an ANSI terminal".

**Before the fix:**
```
Server: "DO TERMINAL-TYPE" (What terminal are you?)
MMTerm: "WONT TERMINAL-TYPE" (I don't support that)
Result: Server assumes ASCII-only terminal
```

## Solution

Added complete telnet terminal type subnegotiation support (RFC 1091):

1. Accept TERMINAL-TYPE option (TELOPT_TTYPE = 24)
2. Handle telnet subnegotiation protocol (SB/SE)
3. Respond with "ANSI" as the terminal type
4. Proactively advertise ANSI support on connection

**After the fix:**
```
1. MMTerm → Server: WILL TERMINAL-TYPE
   (Proactively announces support)

2. Server → MMTerm: DO TERMINAL-TYPE
   (Server wants to know terminal type)

3. Server → MMTerm: IAC SB TERMINAL-TYPE SEND IAC SE
   (Server asks: What terminal type are you?)

4. MMTerm → Server: IAC SB TERMINAL-TYPE IS "ANSI" IAC SE
   (We respond: I'm an ANSI terminal)

5. Server enables ANSI mode! ✅
```

## Technical Changes

### Files Modified

**include/telnet.h**
- Added `inSubneg` state flag for subnegotiation tracking
- Added `subnegBuffer` vector to collect subnegotiation data
- Added methods:
  - `HandleSubnegotiation()` - Process subnegotiation buffer
  - `SendTerminalType()` - Send "ANSI" terminal type response

**src/telnet.cpp**
- Updated `TelnetConnection()` constructor to initialize `inSubneg`
- Added TELOPT_TTYPE to accepted options in `HandleTelnetNegotiation()`
- Updated `Receive()` to parse subnegotiation (IAC SB ... IAC SE)
- Implemented `HandleSubnegotiation()` to detect terminal type requests
- Implemented `SendTerminalType()` to send "ANSI" response
- Added WILL TERMINAL-TYPE to initial connection negotiations

### New Protocol Support

**Telnet Subnegotiation:**
- IAC SB (250) - Subnegotiation Begin
- IAC SE (240) - Subnegotiation End
- Proper IAC escaping within subnegotiations

**Terminal Type Negotiation:**
- SEND (1) - Server requesting terminal type
- IS (0) - Client providing terminal type
- Response: "ANSI"

## Testing

To verify ANSI support is working:

1. Connect to a BBS that checks terminal type
2. Look for ANSI color codes in the output
3. Verify colors and box-drawing characters display correctly
4. No "ASCII mode" warnings from server

Expected behavior:
- ✅ Colors display correctly
- ✅ Box drawing characters work
- ✅ Server menus use ANSI formatting
- ✅ No downgrade to ASCII mode

## Supported Terminal Types

Current implementation responds with "ANSI".

The code can easily be modified in `SendTerminalType()` to send different terminal types:
- "ANSI-BBS" - BBS-specific features
- "VT100" - Basic ANSI compatible
- "XTERM" - Modern terminal emulator
- "ANSI-COLOR" - Explicit color support

## Protocol References

- RFC 854 - Telnet Protocol Specification
- RFC 1091 - Telnet Terminal-Type Option
- TELOPT_TTYPE = 24

## Backward Compatibility

✅ Still works with servers that don't check terminal type
✅ Gracefully handles old telnet implementations
✅ No breaking changes to existing functionality

## Result

**Status:** ✅ COMPLETE

BBS systems now correctly detect MMTerm32 as an ANSI-capable terminal and enable colors, formatting, and box-drawing characters.
