import java.io.FileNotFoundException;
import java.io.IOException;
import java.util.List;
import java.util.Map;
import java.util.Scanner;

/**
 * Command-line interface for the movie recommendation system.
 * Reads data/movies.txt and data/my_ratings.txt from the folder the program is run in.
 */
public class Main {
    private static final int NUM_RECOMMENDATIONS = 10;
    private static final String MOVIES_FILE = "data/movies.txt";
    private static final String RATINGS_FILE = "data/my_ratings.txt";

    public static void main(String[] args) {
        runConsole();
    }

    private static void runConsole() {
        String moviesPath = MOVIES_FILE;
        String ratingsPath = RATINGS_FILE;

        FileParser parser = new FileParser();
        MovieCatalog catalog;
        try {
            catalog = parser.loadMovies(moviesPath);
        } catch (FileNotFoundException e) {
            System.out.println("Error: " + e.getMessage());
            System.out.println("The system cannot run without movie data. Exiting.");
            return;
        }
        if (catalog.isEmpty()) {
            System.out.println("Error: no valid movies were loaded from " + moviesPath + ". Exiting.");
            return;
        }

        Map<Integer, Rating> ratings = parser.loadRatings(ratingsPath, catalog);
        RatingManager ratingManager = new RatingManager(ratings, catalog, ratingsPath);
        RecommendationEngine engine = new RecommendationEngine(catalog);

        System.out.println("Loaded " + catalog.size() + " movies and " + ratings.size() + " ratings.");

        Scanner in = new Scanner(System.in);
        boolean running = true;
        while (running) {
            printMenu();
            String choice = readLine(in);
            if (choice == null) break; 

            switch (choice.trim()) {
                case "1": listMovies(catalog, ratingManager); break;
                case "2": rateMovie(in, ratingManager); break;
                case "3": showRecommendations(engine, ratingManager); break;
                case "4": showMyRatings(catalog, ratingManager); break;
                case "0": running = false; break;
                default: System.out.println("Invalid option. Enter 0-4.");
            }
        }
        System.out.println("Goodbye!");
    }

    // Displays the main menu.
    private static void printMenu() {
        System.out.println();
        System.out.println("===== Movie Recommender =====");
        System.out.println("1. List all movies");
        System.out.println("2. Rate a movie");
        System.out.println("3. Get recommendations");
        System.out.println("4. View my ratings");
        System.out.println("0. Quit");
        System.out.print("Choose an option: ");
    }

    // Lists all movies in the catalog, along with the user's rating if available.
    private static void listMovies(MovieCatalog catalog, RatingManager rm) {
        for (Movie m : catalog.getAllMovies()) {
            Rating r = rm.getRating(m.getId());
            System.out.println(m + (r != null ? "  <- you rated " + r.getRating() : ""));
        }
    }

    // Prompts the user to rate a movie and saves the rating.
    private static void rateMovie(Scanner in, RatingManager rm) {
        System.out.print("Enter movie ID: ");
        Integer movieId = parseIntOrNull(readLine(in));
        if (movieId == null) {
            System.out.println("Invalid movie ID. It must be a whole number.");
            return;
        }
        System.out.print("Enter rating (1-5): ");
        Integer rating = parseIntOrNull(readLine(in));
        if (rating == null) {
            System.out.println("Invalid rating. It must be a whole number from 1 to 5.");
            return;
        }
        try {
            System.out.println(rm.rateMovie(movieId, rating));
        } catch (IllegalArgumentException e) {
            System.out.println("Error: " + e.getMessage());
        } catch (IOException e) {
            System.out.println("Error saving ratings: " + e.getMessage());
        }
    }

    // Displays movie recommendations based on the user's ratings.
    private static void showRecommendations(RecommendationEngine engine, RatingManager rm) {
        Map<Integer, Rating> ratings = rm.getAllRatings();
        List<RecommendationEngine.Recommendation> recs = engine.recommend(ratings, NUM_RECOMMENDATIONS);

        if (engine.getLikedGenres(ratings).isEmpty()) {
            System.out.println("You haven't rated any movies 4 or 5 yet. Here are the most popular movies:");
        } else {
            System.out.println("Recommended for you (score = number of matching genres):");
        }
        if (recs.isEmpty()) {
            System.out.println("No recommendations available.");
            return;
        }
        int rank = 1;
        for (RecommendationEngine.Recommendation r : recs) {
            String scoreText = r.getScore() > 0 ? " [score " + r.getScore() + "]" : "";
            System.out.println(rank++ + ". " + r.getMovie() + scoreText);
        }
    }

    // Displays the user's ratings for movies in the catalog.
    private static void showMyRatings(MovieCatalog catalog, RatingManager rm) {
        if (rm.getAllRatings().isEmpty()) {
            System.out.println("You haven't rated any movies yet.");
            return;
        }
        for (Rating r : rm.getAllRatings().values()) {
            System.out.println(catalog.getMovie(r.getMovieId()).getTitle()
                    + ": " + r.getRating() + "/5 (" + r.getTimestamp() + ")");
        }
    }

    // Reads a line from the scanner, or returns null if there are no more lines.
    private static String readLine(Scanner in) {
        return in.hasNextLine() ? in.nextLine() : null;
    }

    // Parses a string as an integer, returning null if the string is not a valid integer.
    private static Integer parseIntOrNull(String s) {
        if (s == null) return null;
        try {
            return Integer.parseInt(s.trim());
        } catch (NumberFormatException e) {
            return null;
        }
    }
}