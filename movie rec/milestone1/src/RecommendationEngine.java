import java.util.ArrayList;
import java.util.Comparator;
import java.util.HashSet;
import java.util.List;
import java.util.Map;
import java.util.Set;

/**
 * Content-based recommendations using genre matching.
 *
 * For each unrated movie, the score is the number of its genres that appear in
 * movies the user rated highly (4 or 5). Movies are sorted by score (highest first),
 * with avg_rating then num_ratings as tiebreakers.
 *
 * Cold start: if the user has no highly rated movies, the most popular movies
 * are returned instead (avg_rating desc, num_ratings as tiebreaker).
 */
public class RecommendationEngine {
    public static final int HIGH_RATING = 4;

    /** A recommended movie with its similarity score. */
    public static class Recommendation {
        private final Movie movie;
        private final int score;

        public Recommendation(Movie movie, int score) {
            this.movie = movie;
            this.score = score;
        }

        public Movie getMovie() { return movie; }
        public int getScore() { return score; }
    }

    private final MovieCatalog catalog;

    public RecommendationEngine(MovieCatalog catalog) {
        this.catalog = catalog;
    }

    /** Returns up to {@code limit} recommendations sorted by relevance. */
    public List<Recommendation> recommend(Map<Integer, Rating> ratings, int limit) {
        Set<String> likedGenres = getLikedGenres(ratings);
        if (likedGenres.isEmpty()) {
            return popularMovies(ratings, limit);
        }

        List<Recommendation> results = new ArrayList<>();
        for (Movie movie : catalog.getAllMovies()) {
            if (ratings.containsKey(movie.getId())) continue; // skip already rated

            int score = 0;
            for (String genre : movie.getGenres()) {
                if (likedGenres.contains(genre)) score++;
            }
            if (score > 0) {
                results.add(new Recommendation(movie, score));
            }
        }

        results.sort(Comparator.comparingInt(Recommendation::getScore).reversed()
                .thenComparing(r -> r.getMovie().getAvgRating(), Comparator.reverseOrder())
                .thenComparing(r -> r.getMovie().getNumRatings(), Comparator.reverseOrder()));

        return results.subList(0, Math.min(limit, results.size()));
    }

    /** Collects every genre from movies the user rated 4 or 5. */
    public Set<String> getLikedGenres(Map<Integer, Rating> ratings) {
        Set<String> liked = new HashSet<>();
        for (Rating r : ratings.values()) {
            if (r.getRating() >= HIGH_RATING) {
                Movie m = catalog.getMovie(r.getMovieId());
                if (m != null) liked.addAll(m.getGenres());
            }
        }
        return liked;
    }

    // Cold-start fallback: unrated movies sorted by popularity (score 0). 
    private List<Recommendation> popularMovies(Map<Integer, Rating> ratings, int limit) {
        List<Recommendation> results = new ArrayList<>();
        for (Movie movie : catalog.getAllMovies()) {
            if (!ratings.containsKey(movie.getId())) {
                results.add(new Recommendation(movie, 0));
            }
        }
        results.sort(Comparator.comparing((Recommendation r) -> r.getMovie().getAvgRating(), Comparator.reverseOrder())
                .thenComparing(r -> r.getMovie().getNumRatings(), Comparator.reverseOrder()));
        return results.subList(0, Math.min(limit, results.size()));
    }
}
