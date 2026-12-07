import java.util.ArrayList;
import java.util.Collection;
import java.util.LinkedHashMap;
import java.util.List;
import java.util.Map;

/**
 * Stores all movies loaded from movies.txt and allows lookup by id.
 */
public class MovieCatalog {
    private final Map<Integer, Movie> movies = new LinkedHashMap<>();

    // Adds a movie. Returns false if a movie with the same id already exists. 
    public boolean addMovie(Movie movie) {
        if (movies.containsKey(movie.getId())) {
            return false;
        }
        movies.put(movie.getId(), movie);
        return true;
    }

    public Movie getMovie(int id) { return movies.get(id); }
    public boolean contains(int id) { return movies.containsKey(id); }
    public Collection<Movie> getAllMovies() { return movies.values(); }
    public int size() { return movies.size(); }
    public boolean isEmpty() { return movies.isEmpty(); }

    public List<Movie> asList() { return new ArrayList<>(movies.values()); }
}
