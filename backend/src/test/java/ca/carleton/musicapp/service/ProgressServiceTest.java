package ca.carleton.musicapp.service;

import ca.carleton.musicapp.dto.NoteProgressResponse;
import ca.carleton.musicapp.repository.ExerciseResultRepository;
import ca.carleton.musicapp.repository.NoteStatsRow;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;

import java.util.List;

import static org.assertj.core.api.Assertions.assertThat;
import static org.mockito.Mockito.mock;
import static org.mockito.Mockito.verify;
import static org.mockito.Mockito.when;

/** Plain unit test: no Spring context and no database, just a mocked repository. */
class ProgressServiceTest {

    private ExerciseResultRepository repository;
    private ProgressService service;

    @BeforeEach
    void setUp() {
        repository = mock(ExerciseResultRepository.class);
        service = new ProgressService(repository);
    }

    @Test
    void computesAccuracyAndPutsWeakestNotesFirst() {
        when(repository.statsPerNote(null)).thenReturn(List.of(
                new NoteStatsRow("A4", 4L, 4L, 0L, 0L, 2.0),
                new NoteStatsRow("E2", 4L, 1L, 1L, 2L, 30.0),
                new NoteStatsRow("D3", 2L, 1L, 1L, 0L, 12.5)));

        List<NoteProgressResponse> progress = service.perNote(null);

        assertThat(progress).extracting(NoteProgressResponse::note).containsExactly("E2", "D3", "A4");
        assertThat(progress.get(0).accuracy()).isEqualTo(0.25);
        assertThat(progress.get(2).accuracy()).isEqualTo(1.0);
    }

    @Test
    void blankInstrumentMeansAllInstruments() {
        when(repository.statsPerNote(null)).thenReturn(List.of());

        service.perNote("  ");

        verify(repository).statsPerNote(null);
    }
}
