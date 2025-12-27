# MMTerm32 Beta v1.05 - Release Notes

**Release Date:** December 27, 2025
**Author:** Mark Laudenbach

---

## 🎉 What's New in v1.05

### Display & Usability Enhancements

This release focuses on improving the terminal display experience and adding features requested by the BBS community.

#### 🖥️ Standard 80x25 Terminal Size
- Console window automatically sized to classic BBS standard (80 columns × 25 rows)
- Ensures proper rendering of all BBS menus and displays
- Matches expectations of all telnet BBS systems

#### 📜 10,000 Line Scrollback Buffer
- Massively increased from 140 lines to 10,000 lines
- Review entire MajorMUD gaming sessions
- Never lose important quest information or battle logs
- Access via scroll bar, mouse wheel, or PageUp/PageDown keys

#### 🔤 Configurable Console Font
- Default: Consolas 16pt (modern, clean monospace)
- Fully customizable via .cfg file
- Recommended options: Consolas, Lucida Console, Courier New, Terminal
- Adjustable font size for accessibility (12, 16, 20, 24 pixels)

---

## 💾 Installation

1. Download `mmterm32.exe`
2. Place in a folder of your choice
3. Run `mmterm32.exe [database_name]`
4. Configure on first run

---

## ⚙️ Configuration

Font settings can be added to your `database.cfg` file:

```ini
fontname=Consolas
fontsize=16
```

Full configuration file example:
```ini
hostname=playpenbbs.com
port=23
sound=1
forecolor=7
backcolor=0
registered=Your Name
fontname=Consolas
fontsize=16
```

---

## ✅ What Works

- ✅ **ANSI Detection** - Automatic via cursor position reporting (ESC[6n)
- ✅ **80x25 Display** - Properly sized terminal window
- ✅ **10K Scrollback** - Full session history
- ✅ **Custom Fonts** - Configurable display font
- ✅ **Full Color ANSI** - 16-color support
- ✅ **Binary Mode** - 8-bit clean transmission
- ✅ **Macro System** - F1-F10 quick macros
- ✅ **Session Recording** - Capture sessions to file

---

## 🐛 Known Issues

None reported in this release. Please report any issues on GitHub.

---

## 🧪 Testing

Tested and working with:
- The Major BBS / WorldGroup

---

## 📈 Version History

### v1.05 (2025-12-27) - Current Release
- 80x25 standard terminal size
- 10,000 line scrollback buffer
- Configurable font support

### v1.04 (2025-12-27)
- **CRITICAL FIX:** Device Status Report (ESC[6n) for ANSI detection
- BBS now properly detects ANSI support
- Fixed character rendering issues

### v1.03 (2025-12-27)
- Proactive terminal type announcement
- Binary mode support

### v1.02 (2025-12-27)
- Added comprehensive debug logging
- Helped identify root cause of ANSI detection issues

### v1.01 (2025-12-27)
- Fixed ECHO negotiation (WONT instead of WILL)

### v1.00 (2025-12-27)
- Initial release
- Passive telnet negotiation
- Complete rewrite from QuickBASIC to C++

---

## 🚀 Future Roadmap

Planned features for future releases:

- [ ] GUI configuration editor
- [ ] Multiple profile support
- [ ] Enhanced automation scripting
- [ ] Plugin system
- [ ] SSH protocol support
- [ ] Cross-platform builds (Linux/macOS)
- [ ] Save scrollback to file
- [ ] Font preview

---

## 🙏 Credits

- **Will Boyett** - Original MMTerm 2.6 creator (1995)
- **Mark Laudenbach** - MMTerm32 modernization (2025)
- **Major BBS Community** - Testing and feedback

---

## 📝 License

MIT License - See [LICENSE](LICENSE) file for details.

---

## 📞 Support

- **Issues:** [GitHub Issues](https://github.com/TheMajorBBS/MMTerm/issues)
- **Documentation:** See `docs/` folder
- **Community:** MajorMUD forums and Discord

---

## 📦 Files Included

```
mmterm32.exe           - Main executable
README.md              - Project overview
CHANGELOG.md           - Complete version history
LICENSE                - MIT license
MACRO_QUICK_REFERENCE.txt - Macro syntax guide
FEATURES_v1.05.txt     - Detailed feature documentation
EXAMPLE.cfg            - Example configuration file
EXAMPLE.mac            - Example macro file
docs/                  - Additional documentation
```

---

**Thank you for using MMTerm32!** 🎮✨

Enjoy your BBS adventures with proper ANSI colors, a spacious scrollback buffer, and your choice of font!
