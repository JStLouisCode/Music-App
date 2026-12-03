package ca.carleton.musicapp.repository;

import ca.carleton.musicapp.model.AttemptOutcome;
import ca.carleton.musicapp.model.ExerciseResult;
import ca.carleton.musicapp.model.PracticeSession;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.boot.data.jpa.test.autoconfigure.DataJpaTest;
import org.springframework.boot.jpa.test.autoconfigure.TestEntityManager;

import java.time.Instant;
import java.util.List;
import java.util.UUID;

import static org.assertj.core.api.Assertions.assertThat;
import static org.assertj.core.api.Assertions.offset;

/** Checks the per-note aggregate query against a real (in-memory H2) database. */
@DataJpaTest
class ExerciseResultRepositoryTest {

    @Autowired
    private ExerciseResultRepository repository;

    @Autowired
    private TestEntityManager entityManager;

    @BeforeEach
    void setUp() {
        PracticeSession guitar = session("guitar");
        guitar.addResult(new ExerciseResult("A4", "A4", 441.0, 3.9, AttemptOutcome.CORRECT, 1, 2000));
        guitar.addResult(new ExerciseResult("A4", "A#4", 470.0, -6.1, AttemptOutcome.INCORRECT, 2, 3000));
        guitar.addResult(new ExerciseResult("E2", null, null, null, AttemptOutcome.UNRECOGNIZED, 3, 5000));
        entityManager.persist(guitar);

        PracticeSession piano = session("piano");
        piano.addResult(new ExerciseResult("A4", "A4", 440.0, 0.0, AttemptOutcome.CORRECT, 1, 1500));
        entityManager.persist(piano);

        entityManager.flush();
        entityManager.clear();
    }

    @Test
    void countsOutcomesPerNoteAcrossInstruments() {
        List<NoteStatsRow> rows = repository.statsPerNote(null);

        assertThat(rows).hasSize(2);
        NoteStatsRow a4 = find(rows, "A4");
        assertThat(a4.exercises()).isEqualTo(3);
        assertThat(a4.correct()).isEqualTo(2);
        assertThat(a4.incorrect()).isEqualTo(1);
        assertThat(a4.unrecognized()).isZero();
        assertThat(a4.averageAbsCentsOffset()).isCloseTo(10.0 / 3, offset(1e-9));

        NoteStatsRow e2 = find(rows, "E2");
        assertThat(e2.unrecognized()).isEqualTo(1);
        assertThat(e2.averageAbsCentsOffset()).isNull();
    }

    @Test
    void filtersByInstrument() {
        List<NoteStatsRow> rows = repository.statsPerNote("piano");

        assertThat(rows).singleElement().satisfies(r -> {
            assertThat(r.requestedNote()).isEqualTo("A4");
            assertThat(r.exercises()).isEqualTo(1);
        });
    }

    private static PracticeSession session(String instrument) {
        return new PracticeSession(UUID.randomUUID(), instrument, "standard",
                Instant.parse("2026-10-28T15:00:00Z"), null);
    }

    private static NoteStatsRow find(List<NoteStatsRow> rows, String note) {
        return rows.stream().filter(r -> r.requestedNote().equals(note)).findFirst().orElseThrow();
    }
}
