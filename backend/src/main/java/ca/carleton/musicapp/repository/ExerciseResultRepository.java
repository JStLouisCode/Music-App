package ca.carleton.musicapp.repository;

import ca.carleton.musicapp.model.ExerciseResult;
import org.springframework.data.jpa.repository.JpaRepository;
import org.springframework.data.jpa.repository.Query;
import org.springframework.data.repository.query.Param;

import java.util.List;

public interface ExerciseResultRepository extends JpaRepository<ExerciseResult, Long> {

    /**
     * Totals per requested note, counted in the database rather than in Java.
     * Pass {@code null} as the instrument to include every instrument.
     */
    @Query("""
            select new ca.carleton.musicapp.repository.NoteStatsRow(
                r.requestedNote,
                count(r),
                sum(case when r.outcome = ca.carleton.musicapp.model.AttemptOutcome.CORRECT then 1L else 0L end),
                sum(case when r.outcome = ca.carleton.musicapp.model.AttemptOutcome.INCORRECT then 1L else 0L end),
                sum(case when r.outcome = ca.carleton.musicapp.model.AttemptOutcome.UNRECOGNIZED then 1L else 0L end),
                avg(abs(r.centsOffset)))
            from ExerciseResult r
            where (:instrument is null or r.session.instrument = :instrument)
            group by r.requestedNote
            """)
    List<NoteStatsRow> statsPerNote(@Param("instrument") String instrument);
}
