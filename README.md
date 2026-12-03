# Basketball Season Analyzer

## Project Purpose

A C++ application designed to provide basketball players, coaches, and teams with a centralized platform to quickly and efficiently record, organize, analyze, compare, and display relevant player and team statistics.

## Functional Features

| Option | Feature | Description |
| --- | --- | --- |
| 1 | Register a player | Add players to the team roster. |
| 2 | Display team roster | View all registered players. |
| 3 | Record player game statistics | Record individual player performance for a specific game. |
| 4 | View player game history | Display previously recorded game statistics. |
| 5 | Analyze player season statistics | Calculate season totals, averages, and efficiency metrics. |
| 6 | Analyze custom game range | Analyze performance within a selected range of games. |
| 7 | Compare players | Compare two players' statistical performance side by side. |
| 8 | View team statistics | Calculate combined team totals, averages, and efficiency metrics. |
| 9 | Exit program | Terminate the application. |

## C++ Programming Concepts

| Concept | Application |
| --- | --- |
| Variables and data types | Store names, statistics, and menu selections. |
| Constants | Define maximum player and game capacities. |
| Arithmetic operators | Calculate points, averages, and percentages. |
| Input and output | Receive user input and display results. |
| Strings | Store player names and text. |
| Conditional statements | Validate inputs and control program behavior. |
| Switch statements | Navigate the main menu. |
| For and while loops | Process statistics and repeat user prompts. |
| Functions | Divide the program into reusable components. |
| One-dimensional arrays | Store player names and comparison totals. |
| Boolean variables | Track whether games have been recorded. |
| Two-dimensional arrays | Store statistics by player and game. |
| Nested loops | Aggregate individual and team statistics. |
| String stream processing | Validate numerical input. |

## Statistical Formulas

| Statistic | Formula |
| --- | --- |
| Total points (PTS) | 2 × FGM + 3PM + FTM |
| Per-game average | Statistical total ÷ recorded games |
| Field goal percentage (FG%) | FGM ÷ FGA × 100 |
| Three-point percentage (3P%) | 3PM ÷ 3PA × 100 |
| Free throw percentage (FT%) | FTM ÷ FTA × 100 |
| Two-point percentage (2P%) | (FGM − 3PM) ÷ (FGA − 3PA) × 100 |
| Effective field goal percentage (eFG%) | (FGM + 0.5 × 3PM) ÷ FGA × 100 |
| Estimated true shooting percentage (TS%) | PTS ÷ [2 × (FGA + 0.44 × FTA)] × 100 |
| Assist-to-turnover ratio | AST ÷ TO |

FGM/FGA = field goals made/attempted (including three-pointers); 3PM/3PA = three-pointers made/attempted; FTM/FTA = free throws made/attempted; AST = assists; TO = turnovers.

Shooting percentages are calculated from aggregate makes and attempts rather than averaging individual game percentages. Undefined ratios are displayed as `N/A`. Team per-game averages use the number of distinct recorded team games.

## Compilation and Execution

From the project directory, using a C++11-compatible Clang compiler:

```bash
clang++ -std=c++11 main.cpp -o main
./main
```

No external libraries are required.

## Input Validation and Error Handling

| Validation | Protection implemented |
| --- | --- |
| Menu selection | Only accepts integers from 1–9. |
| Player registration | Rejects blank names and prevents exceeding roster capacity. |
| Player selection | Only accepts registered player numbers. |
| Game selection | Only accepts game numbers from 1–100. |
| Numerical input | Rejects incorrect data types and extra input; minutes may contain decimals. |
| Statistical boundaries | Rejects negative values and values above defined limits (up to 1,000, subject to shooting constraints). |
| Duplicate games | Prevents recording the same player and game twice. |
| Field goals | Made shots cannot exceed attempted shots. |
| Three-pointers | Must be mathematically consistent with overall field goals. |
| Free throws | Made free throws cannot exceed attempted free throws. |
| Custom ranges | Ending game cannot precede starting game. |
| Player comparisons | Prevents self-comparison and comparisons without recorded data. |
| Missing statistics | Handles players and game ranges without recorded data. |
| Division by zero | Displays `N/A` for undefined ratios. |

## Design Decisions

- **Console-based interface:** The application was intentionally designed to prioritize functionality, simplicity, and straightforward navigation. The primary focus was to develop an efficient and reliable statistical analysis tool rather than emphasize visual presentation.
- **Fixed-size arrays:** Support up to 20 players and 100 games per player while applying the array concepts covered in the course.
- **Mathematical consistency over realism:** The application accommodates traditional basketball, fantasy leagues, simulated competitions, and custom game formats. It prioritizes valid data types, mathematical consistency, and defined input boundaries rather than league-specific performance restrictions.
- **Automatic statistical calculations:** Points are calculated directly from shooting statistics, avoiding redundant manual input.
- **Missing data versus zero-valued data:** Unrecorded games are distinguished from recorded games containing zero statistics.
- **Reusable statistical functions:** Shared formulas maintain consistency across individual, comparative, and team analyses.

## Current Limitations

| Limitation | Current behavior |
| --- | --- |
| Data persistence | Statistics are stored in memory and lost when the program exits. |
| Player capacity | Maximum of 20 registered players. |
| Game capacity | Maximum of 100 games per player. |
| Team management | One team per session. |
| Record editing | Previously recorded statistics cannot be edited or deleted. |
| User interface | Terminal-based rather than graphical. |
| Team statistics | Calculations depend on the individual game records entered; incomplete records may produce incomplete team totals. |

## Formal Testing

All nine menu options were exercised using fictional basketball statistics. Testing covered player registration, roster management, game recording, game history, season and custom-range analysis, player comparisons, team statistics, and program termination.

Additional tests covered invalid input, inconsistent shooting statistics, duplicate game records, invalid game ranges, missing data, self-comparison, and zero-denominator calculations. Statistical results were checked against expected calculations. All documented test cases passed; testing was not exhaustive across every possible input or capacity boundary.

Detailed results and terminal output are available in the [Formal Testing Report](Formal_Testing_Documentation.docx).

## Future Improvements

| Improvement | Description |
| --- | --- |
| Persistent data storage | Implement permanent storage to retain player and team statistics between sessions. |
| Data management | Allow users to edit, update, and delete previously recorded statistics. |
| Multiple teams | Support the creation and management of multiple basketball teams. |
| Multiple seasons | Organize statistics by season and maintain historical records. |
| Historical analysis | Compare player and team performance across previous and current seasons. |
| File import and export | Allow users to import existing statistical data and export reports. |
| Image-based data entry | Extract statistics from photographs, screenshots, and basketball box scores to reduce manual data entry, with user verification before saving. |
| Advanced basketball analytics | Incorporate additional performance metrics and statistical analysis tools. |
| Data visualization | Introduce interactive graphs, charts, and performance trends. |
| Graphical user interface | Develop a more accessible and user-friendly interface, potentially through a web application. |
| Predictive analytics and AI | Explore machine learning and statistical prediction models to forecast future player and team performance using sufficient historical data. |

## Long-Term Vision

The long-term vision for the Basketball Season Analyzer is to evolve into a comprehensive basketball data management and analytics platform. Future development will focus on improving the user experience, reducing manual data entry, expanding analytical capabilities, and incorporating predictive models to support data-driven decision-making. As my programming knowledge and experience continue to develop, I also intend to improve the application's underlying architecture, efficiency, and scalability.
