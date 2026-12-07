/**
 * Represents one user rating from my_ratings.txt.
 */
public class Rating {
    private final int movieId;
    private final int rating;      // 1 to 5
    private final String timestamp; // YYYY-MM-DD

    public Rating(int movieId, int rating, String timestamp) {
        this.movieId = movieId;
        this.rating = rating;
        this.timestamp = timestamp;
    }

    public int getMovieId() { return movieId; }
    public int getRating() { return rating; }
    public String getTimestamp() { return timestamp; }

    // Converts this rating back to a line in my_ratings.txt format. 
    public String toFileLine() {
        return movieId + "," + rating + "," + timestamp;
    }
}
