import 'package:music_app/domain/attempt_outcome.dart';
import 'package:music_app/domain/note.dart';
import 'package:music_app/domain/practice_session.dart';

/// JSON in the exact shape of the backend's `PracticeSessionRequest`.
Map<String, Object?> sessionToJson(PracticeSession s) => {
  'clientSessionId': s.clientSessionId,
  'instrument': s.instrument,
  'tuning': s.tuning,
  'startedAt': s.startedAt.toUtc().toIso8601String(),
  'endedAt': s.endedAt?.toUtc().toIso8601String(),
  'results': s.results.map(_resultToJson).toList(),
};

/// Reverse of [sessionToJson], for reading sessions back from local storage.
PracticeSession sessionFromJson(Map<String, Object?> json) => PracticeSession(
  clientSessionId: json['clientSessionId']! as String,
  instrument: json['instrument']! as String,
  tuning: json['tuning']! as String,
  startedAt: DateTime.parse(json['startedAt']! as String),
  endedAt: json['endedAt'] == null
      ? null
      : DateTime.parse(json['endedAt']! as String),
  results: (json['results']! as List)
      .map((r) => _resultFromJson((r as Map).cast<String, Object?>()))
      .toList(),
);

Map<String, Object?> _resultToJson(ExerciseResult r) => {
  'requestedNote': r.requestedNote.toString(),
  'detectedNote': r.detectedNote?.toString(),
  'detectedFrequencyHz': r.detectedFrequencyHz,
  'centsOffset': r.centsOffset,
  // The backend enum is CORRECT / INCORRECT / UNRECOGNIZED.
  'outcome': r.outcome.name.toUpperCase(),
  'attempts': r.attempts,
  'durationMs': r.duration.inMilliseconds,
};

ExerciseResult _resultFromJson(Map<String, Object?> json) => ExerciseResult(
  requestedNote: Note.parse(json['requestedNote']! as String),
  detectedNote: json['detectedNote'] == null
      ? null
      : Note.parse(json['detectedNote']! as String),
  detectedFrequencyHz: (json['detectedFrequencyHz'] as num?)?.toDouble(),
  centsOffset: (json['centsOffset'] as num?)?.toDouble(),
  outcome: AttemptOutcome.values.byName(
    (json['outcome']! as String).toLowerCase(),
  ),
  attempts: json['attempts']! as int,
  duration: Duration(milliseconds: json['durationMs']! as int),
);
