package ca.carleton.musicapp.repository;

/**
 * Raw per-note totals computed by the database. The service turns these into the
 * {@code NoteProgressResponse} the phone sees.
 *
 * @param requestedNote          note the user was asked to play, e.g. "A4"
 * @param exercises              how many exercises asked for this note
 * @param correct                exercises that ended CORRECT
 * @param incorrect              exercises that ended INCORRECT
 * @param unrecognized           exercises that ended UNRECOGNIZED
 * @param averageAbsCentsOffset  mean distance from the target pitch in cents, ignoring
 *                               exercises with no detected pitch; null if there were none
 */
public record NoteStatsRow(
        String requestedNote,
        Long exercises,
        Long correct,
        Long incorrect,
        Long unrecognized,
        Double averageAbsCentsOffset) {
}
