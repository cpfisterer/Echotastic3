# Echotastic3
<img width="256" height="256" alt="image" src="https://github.com/user-attachments/assets/81ed8635-8984-4a72-9386-80e680b5132e" /> 

Echotastic has been created to be a relatively easy to use fish counting tool and many of the design decisions were intended to speed this process through limiting the number of options and optimizing performance where possible. The impetus to develop this program came from a desire to standardize the data processing methodologies across the sonar projects in the Yukon and Kuskokwim rivers. The goal was to create a customized package specific for our needs that would simplify the manual counting process for field technicians while at the same time providing a foundation for future sonar research. Currently, Echotastic will read Simrad EK60 data files (.RAW), DIDSON files (.DDF version 3 and 4), ARIS Files, newer BioSonics files, and EdgeTech side-scan files (.JSF). One limitation to be aware of; Echotastic assumes all collection settings remain constant throughout the file. Although possible to load a file that may contain data from different channels (in the case of EdgeTech data), the settings of the first ping will be used throughout the entire file.\

## Attribution

If you use or adapt this code in your own software, scripts, or documentation, please include attribution to **Echotastic3** (`[https://github.com/cpfisterer/Echotastic3/ Carl Pfisterer]`) and retain the original license notice.
