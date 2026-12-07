import java.util.List;

/**
 * Represents a single movie from movies.txt.
 */
public class Movie {
    private final int id;
    private final String title;
    private final String director;
    private final int year;
    private final List<String> genres;
    private final double avgRating;
    private final int numRatings;

    // Constructs a Movie object with the given attributes.
    public Movie(int id, String title, String director, int year,
                 List<String> genres, double avgRating, int numRatings) {
        this.id = id;
        this.title = title;
        this.director = director;
        this.year = year;
        this.genres = genres;
        this.avgRating = avgRating;
        this.numRatings = numRatings;
    }

    public int getId() { return id; }
    public String getTitle() { return title; }
    public String getDirector() { return director; }
    public int getYear() { return year; }
    public List<String> getGenres() { return genres; }
    public double getAvgRating() { return avgRating; }
    public int getNumRatings() { return numRatings; }

    // Returns a string representation of the movie, including its ID, title, year, director, genres, average rating, and number of ratings.
    @Override
    public String toString() {
        return String.format("[%d] %s (%d) - %s | %s | avg %.1f (%d ratings)",
                id, title, year, director, String.join(", ", genres), avgRating, numRatings);
    }
}
