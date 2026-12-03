package ca.carleton.musicapp.dto;

/**
 * How well the user does on one note, across every uploaded session.
 *
 * @param note                   note the user was asked to play, e.g. "E2"
 * @param exercises              how many times this note was asked for
 * @param correct                exercises that ended CORRECT
 * @param incorrect              exercises that ended INCORRECT
 * @param unrecognized           exercises that ended UNRECOGNIZED (silence or unclear audio)
 * @param accuracy               correct / exercises, from 0.0 to 1.0
 * @param averageAbsCentsOffset  mean distance from the target pitch in cents when a pitch
 *                               was detected; null if a pitch was never detected
 */
public record NoteProgressResponse(
        String note,
        long exercises,
        long correct,
        long incorrect,
        long unrecognized,
        double accuracy,
        Double averageAbsCentsOffset) {
}
