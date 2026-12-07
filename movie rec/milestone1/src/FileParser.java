import java.io.BufferedReader;
import java.io.File;
import java.io.FileNotFoundException;
import java.io.FileReader;
import java.io.IOException;
import java.time.LocalDate;
import java.time.format.DateTimeParseException;
import java.util.ArrayList;
import java.util.LinkedHashMap;
import java.util.List;
import java.util.Map;

/**
 * Reads and parses movies.txt and my_ratings.txt.
 * Malformed lines are logged with their line number and skipped.
 */
public class FileParser {
    private static final int MOVIE_FIELDS = 7;
    private static final int RATING_FIELDS = 3;

    /**
     * Loads the movie catalog.
     * @throws FileNotFoundException if movies.txt does not exist (system cannot run without it)
     */
    public MovieCatalog loadMovies(String path) throws FileNotFoundException {
        File file = new File(path);
        if (!file.exists()) {
            throw new FileNotFoundException("Movie file not found: " + path);
        }

        MovieCatalog catalog = new MovieCatalog();
        try (BufferedReader reader = new BufferedReader(new FileReader(file))) {
            String line;
            int lineNum = 0;
            while ((line = reader.readLine()) != null) {
                lineNum++;
                if (line.trim().isEmpty()) continue;
                if (lineNum == 1 && line.startsWith("movie_id")) continue; // skip header row

                Movie movie = parseMovieLine(line, lineNum);
                if (movie != null && !catalog.addMovie(movie)) {
                    warn(path, lineNum, "duplicate movie_id " + movie.getId());
                }
            }
        } catch (IOException e) {
            System.out.println("Error reading " + path + ": " + e.getMessage());
        }
        return catalog;
    }

    // Parses one line of movies.txt. Returns null if the line is malformed. 
    private Movie parseMovieLine(String line, int lineNum) {
        String[] parts = line.split(",", -1);
        if (parts.length != MOVIE_FIELDS) {
            warn("movies.txt", lineNum, "expected " + MOVIE_FIELDS + " fields but found " + parts.length);
            return null;
        }
        try {
            int id = Integer.parseInt(parts[0].trim());
            String title = parts[1].trim();
            String director = parts[2].trim();
            int year = Integer.parseInt(parts[3].trim());
            List<String> genres = new ArrayList<>();
            for (String g : parts[4].split(";")) {
                if (!g.trim().isEmpty()) genres.add(g.trim());
            }
            double avgRating = Double.parseDouble(parts[5].trim());
            int numRatings = Integer.parseInt(parts[6].trim());

            if (title.isEmpty()) {
                warn("movies.txt", lineNum, "empty title");
                return null;
            }
            if (genres.isEmpty()) {
                warn("movies.txt", lineNum, "no genres listed");
                return null;
            }
            return new Movie(id, title, director, year, genres, avgRating, numRatings);
        } catch (NumberFormatException e) {
            warn("movies.txt", lineNum, "invalid number (" + e.getMessage() + ")");
            return null;
        }
    }

    /**
     * Loads the user's ratings. A missing file is normal for a new user,
     * so an empty map is returned in that case.
     * Ratings for movies not in the catalog are skipped.
     */
    public Map<Integer, Rating> loadRatings(String path, MovieCatalog catalog) {
        Map<Integer, Rating> ratings = new LinkedHashMap<>();
        File file = new File(path);
        if (!file.exists()) {
            System.out.println("No ratings file found. Starting with no ratings.");
            return ratings;
        }

        try (BufferedReader reader = new BufferedReader(new FileReader(file))) {
            String line;
            int lineNum = 0;
            while ((line = reader.readLine()) != null) {
                lineNum++;
                if (line.trim().isEmpty()) continue;
                if (lineNum == 1 && line.startsWith("movie_id")) continue; // skip header row

                Rating r = parseRatingLine(line, lineNum);
                if (r == null) continue;
                if (!catalog.contains(r.getMovieId())) {
                    warn("my_ratings.txt", lineNum, "movie_id " + r.getMovieId() + " not in catalog");
                    continue;
                }
                // If a movie appears twice, the later line wins
                ratings.put(r.getMovieId(), r);
            }
        } catch (IOException e) {
            System.out.println("Error reading " + path + ": " + e.getMessage());
        }
        return ratings;
    }

    // Parses one line of my_ratings.txt. Returns null if the line is malformed. 
    private Rating parseRatingLine(String line, int lineNum) {
        String[] parts = line.split(",", -1);
        if (parts.length != RATING_FIELDS) {
            warn("my_ratings.txt", lineNum, "expected " + RATING_FIELDS + " fields but found " + parts.length);
            return null;
        }
        try {
            int movieId = Integer.parseInt(parts[0].trim());
            int rating = Integer.parseInt(parts[1].trim());
            String timestamp = parts[2].trim();

            if (rating < 1 || rating > 5) {
                warn("my_ratings.txt", lineNum, "rating " + rating + " is not between 1 and 5");
                return null;
            }
            LocalDate.parse(timestamp); // validates YYYY-MM-DD
            return new Rating(movieId, rating, timestamp);
        } catch (NumberFormatException e) {
            warn("my_ratings.txt", lineNum, "invalid number (" + e.getMessage() + ")");
        } catch (DateTimeParseException e) {
            warn("my_ratings.txt", lineNum, "invalid date '" + parts[2].trim() + "' (expected YYYY-MM-DD)");
        }
        return null;
    }

    private void warn(String file, int lineNum, String reason) {
        System.out.println("Warning: " + file + " line " + lineNum + " skipped - " + reason);
    }
}
