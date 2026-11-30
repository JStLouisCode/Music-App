package ca.carleton.musicapp.service;

import ca.carleton.musicapp.dto.NoteProgressResponse;
import ca.carleton.musicapp.repository.ExerciseResultRepository;
import ca.carleton.musicapp.repository.NoteStatsRow;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

import java.util.Comparator;
import java.util.List;

/**
 * Turns stored exercise results into progress figures for the app's progress screen.
 */
@Service
public class ProgressService {

    /** Weakest notes first, so the app can show "notes to practise" at the top. */
    static final Comparator<NoteProgressResponse> WEAKEST_FIRST =
            Comparator.comparingDouble(NoteProgressResponse::accuracy)
                    .thenComparing(NoteProgressResponse::exercises, Comparator.reverseOrder())
                    .thenComparing(NoteProgressResponse::note);

    private final ExerciseResultRepository repository;

    public ProgressService(ExerciseResultRepository repository) {
        this.repository = repository;
    }

    /**
     * Progress per note, weakest first.
     *
     * @param instrument only count sessions for this instrument, or null for all
     */
    // TODO: once sign-in (Entra External ID) is added, only count the caller's own sessions.
    @Transactional(readOnly = true)
    public List<NoteProgressResponse> perNote(String instrument) {
        String filter = (instrument == null || instrument.isBlank()) ? null : instrument;
        return repository.statsPerNote(filter).stream()
                .map(ProgressService::toResponse)
                .sorted(WEAKEST_FIRST)
                .toList();
    }

    static NoteProgressResponse toResponse(NoteStatsRow row) {
        long exercises = row.exercises();
        long correct = row.correct();
        double accuracy = exercises == 0 ? 0.0 : (double) correct / exercises;
        return new NoteProgressResponse(row.requestedNote(), exercises, correct, row.incorrect(),
                row.unrecognized(), accuracy, row.averageAbsCentsOffset());
    }
}
