# Movie Recommendation System (COMPSCI 2ME3 Group Project)

A command-line Java application that loads a movie catalog and the user's ratings, lets the user rate movies, and recommends unwatched movies using content-based filtering (genre matching).

## Requirements
- Java 17 or newer (JDK). Check with `java -version`.
- No external libraries; only the Java standard library.

## How to Compile and Run
From the `milestone1` folder:

```bash
cd milestone1
javac -d out src/*.java
java -cp out Main
```

By default the program reads `data/movies.txt` and `data/my_ratings.txt` (relative to `milestone1`). You can pass other paths:

```bash
java -cp out Main path/to/movies.txt path/to/my_ratings.txt
```

## Directory Structure
| Path | Purpose |
|---|---|
| `milestone1/src` | Java source code |
| `milestone1/data` | Data files (`movies.txt`, `my_ratings.txt`) |
| `milestone1/docs` | Team Contract and Software Requirements & Design Document |

## Source Files
| File | Responsibility |
|---|---|
| `Movie.java` | Data class for one movie |
| `Rating.java` | Data class for one user rating |
| `MovieCatalog.java` | Stores all movies, lookup by id |
| `FileParser.java` | Reads and validates both data files, logs and skips malformed lines |
| `RatingManager.java` | Validates, adds/updates and saves ratings to `my_ratings.txt` |
| `RecommendationEngine.java` | Content-based recommendations (genre matching, cold-start fallback) |
| `Main.java` | Command-line menu |

## Data File Formats
**movies.txt** (required): one movie per line, comma-separated:
```
movie_id,title,director,year,genres,avg_rating,num_ratings
1,The Dark Knight,Christopher Nolan,2008,Action;Crime;Drama,4.7,48
```
- `genres` can have multiple values separated by semicolons.
- Fields must not contain commas.
- If this file is missing, the program prints an error and exits.

**my_ratings.txt** (optional): one rating per line:
```
movie_id,rating,timestamp
1,5,2025-01-15
```
- `rating` is an integer from 1 to 5; `timestamp` is `YYYY-MM-DD`.
- If this file is missing, it is created when the user rates their first movie.

Malformed lines in either file are skipped with a warning showing the line number.
