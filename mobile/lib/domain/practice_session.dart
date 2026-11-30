import 'dart:math' as math;

import 'package:music_app/domain/attempt_outcome.dart';
import 'package:music_app/domain/note.dart';

/// One finished exercise: the note asked for and how the attempt went.
///
/// Mirrors the backend's `ExerciseResultRequest`. Only the result is kept: raw
/// microphone audio never leaves the phone.
class ExerciseResult {
  const ExerciseResult({
    required this.requestedNote,
    required this.outcome,
    required this.attempts,
    required this.duration,
    this.detectedNote,
    this.detectedFrequencyHz,
    this.centsOffset,
  }) : assert(attempts >= 1);

  /// Builds a result from what the recognizer heard.
  ///
  /// [detectedHz] is null when no clear pitch was found; the detected note and
  /// cents offset are then left empty.
  factory ExerciseResult.fromDetection({
    required Note requested,
    required double? detectedHz,
    required AttemptOutcome outcome,
    required int attempts,
    required Duration duration,
  }) {
    final heard = detectedHz != null && detectedHz > 0;
    return ExerciseResult(
      requestedNote: requested,
      detectedNote: heard ? Note.nearest(detectedHz) : null,
      detectedFrequencyHz: heard ? detectedHz : null,
      centsOffset: heard ? requested.centsFrom(detectedHz) : null,
      outcome: outcome,
      attempts: attempts,
      duration: duration,
    );
  }

  final Note requestedNote;

  /// Nearest note to what was heard, or null when nothing was recognized.
  final Note? detectedNote;
  final double? detectedFrequencyHz;

  /// Distance from [requestedNote] in cents; positive is sharp, negative is flat.
  final double? centsOffset;
  final AttemptOutcome outcome;
  final int attempts;
  final Duration duration;
}

/// A practice session recorded on the phone, ready to sync to the backend.
///
/// Mirrors the backend's `PracticeSessionRequest`.
class PracticeSession {
  const PracticeSession({
    required this.clientSessionId,
    required this.instrument,
    required this.tuning,
    required this.startedAt,
    required this.results,
    this.endedAt,
  });

  /// Created on the phone when the session starts (see [newClientSessionId]).
  /// The backend uses it to recognize a retried upload, so it must never change.
  final String clientSessionId;
  final String instrument;
  final String tuning;
  final DateTime startedAt;
  final DateTime? endedAt;
  final List<ExerciseResult> results;
}

/// A random (version 4) UUID such as `3f2b8c1e-9a4d-4c7e-b1f0-2d6e8a9c0b13`.
String newClientSessionId([math.Random? random]) {
  final rng = random ?? math.Random.secure();
  final bytes = List<int>.generate(16, (_) => rng.nextInt(256));
  bytes[6] = (bytes[6] & 0x0f) | 0x40; // version 4
  bytes[8] = (bytes[8] & 0x3f) | 0x80; // RFC 4122 variant
  final hex = bytes.map((b) => b.toRadixString(16).padLeft(2, '0')).join();
  return '${hex.substring(0, 8)}-${hex.substring(8, 12)}-'
      '${hex.substring(12, 16)}-${hex.substring(16, 20)}-${hex.substring(20)}';
}
