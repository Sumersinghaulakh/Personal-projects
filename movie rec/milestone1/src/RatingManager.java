import java.io.BufferedWriter;
import java.io.File;
import java.io.FileWriter;
import java.io.IOException;
import java.time.LocalDate;
import java.util.Collections;
import java.util.Map;

/**
 * Manages the user's ratings: validation, adding/updating, and saving to my_ratings.txt.
 */
public class RatingManager {
    public static final String HEADER = "movie_id,rating,timestamp";

    private final Map<Integer, Rating> ratings; // movieId -> Rating
    private final MovieCatalog catalog;
    private final String ratingsPath;

    public RatingManager(Map<Integer, Rating> ratings, MovieCatalog catalog, String ratingsPath) {
        this.ratings = ratings;
        this.catalog = catalog;
        this.ratingsPath = ratingsPath;
    }

    /**
     * Adds a new rating or updates an existing one, then saves to file.
     * @return a message describing the result
     * @throws IllegalArgumentException if the movie id doesn't exist or rating is not 1-5
     */
    public String rateMovie(int movieId, int rating) throws IOException {
        if (!catalog.contains(movieId)) {
            throw new IllegalArgumentException("No movie with id " + movieId + ".");
        }
        if (rating < 1 || rating > 5) {
            throw new IllegalArgumentException("Rating must be an integer from 1 to 5.");
        }

        boolean isUpdate = ratings.containsKey(movieId);
        ratings.put(movieId, new Rating(movieId, rating, LocalDate.now().toString()));
        saveRatings();

        String title = catalog.getMovie(movieId).getTitle();
        return (isUpdate ? "Updated" : "Saved") + " rating for " + title + ": " + rating + "/5";
    }

    /**
     * Rewrites my_ratings.txt (header row + all current ratings).
     * Creates the file (and data folder) if it doesn't exist yet.
     */
    public void saveRatings() throws IOException {
        File file = new File(ratingsPath);
        File parent = file.getParentFile();
        if (parent != null && !parent.exists()) {
            parent.mkdirs();
        }
        try (BufferedWriter writer = new BufferedWriter(new FileWriter(file))) {
            writer.write(HEADER);
            writer.newLine();
            for (Rating r : ratings.values()) {
                writer.write(r.toFileLine());
                writer.newLine();
            }
        }
    }

    public Rating getRating(int movieId) { return ratings.get(movieId); }
    public boolean hasRated(int movieId) { return ratings.containsKey(movieId); }
    public Map<Integer, Rating> getAllRatings() { return Collections.unmodifiableMap(ratings); }
}
