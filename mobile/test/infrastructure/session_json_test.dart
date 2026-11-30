import 'package:flutter_test/flutter_test.dart';
import 'package:music_app/domain/attempt_outcome.dart';
import 'package:music_app/domain/note.dart';
import 'package:music_app/domain/practice_session.dart';
import 'package:music_app/infrastructure/session_json.dart';

PracticeSession sampleSession({
  String id = '3f2b8c1e-9a4d-4c7e-b1f0-2d6e8a9c0b13',
}) {
  return PracticeSession(
    clientSessionId: id,
    instrument: 'guitar',
    tuning: 'standard',
    startedAt: DateTime.utc(2026, 10, 28, 15),
    endedAt: DateTime.utc(2026, 10, 28, 15, 5),
    results: [
      ExerciseResult.fromDetection(
        requested: Note.parse('A4'),
        detectedHz: 440.8,
        outcome: AttemptOutcome.correct,
        attempts: 1,
        duration: const Duration(milliseconds: 2100),
      ),
      ExerciseResult.fromDetection(
        requested: Note.parse('E2'),
        detectedHz: null,
        outcome: AttemptOutcome.unrecognized,
        attempts: 3,
        duration: const Duration(milliseconds: 6400),
      ),
    ],
  );
}

void main() {
  test('matches the backend PracticeSessionRequest field by field', () {
    final json = sessionToJson(sampleSession());

    expect(json['clientSessionId'], '3f2b8c1e-9a4d-4c7e-b1f0-2d6e8a9c0b13');
    expect(json['instrument'], 'guitar');
    expect(json['tuning'], 'standard');
    expect(json['startedAt'], '2026-10-28T15:00:00.000Z');
    expect(json['endedAt'], '2026-10-28T15:05:00.000Z');

    final results = json['results']! as List;
    expect(results.first, {
      'requestedNote': 'A4',
      'detectedNote': 'A4',
      'detectedFrequencyHz': 440.8,
      'centsOffset': closeTo(3.15, 0.01),
      'outcome': 'CORRECT',
      'attempts': 1,
      'durationMs': 2100,
    });
    expect(results.last, {
      'requestedNote': 'E2',
      'detectedNote': null,
      'detectedFrequencyHz': null,
      'centsOffset': null,
      'outcome': 'UNRECOGNIZED',
      'attempts': 3,
      'durationMs': 6400,
    });
  });

  test('local times are sent as UTC', () {
    final local = PracticeSession(
      clientSessionId: 'id',
      instrument: 'piano',
      tuning: 'A440',
      startedAt: DateTime.utc(2026, 10, 28, 15).toLocal(),
      results: const [],
    );

    expect(sessionToJson(local)['startedAt'], '2026-10-28T15:00:00.000Z');
    expect(sessionToJson(local)['endedAt'], isNull);
  });

  test('reads back what it writes', () {
    final original = sampleSession();
    final copy = sessionFromJson(sessionToJson(original));

    expect(sessionToJson(copy), sessionToJson(original));
  });
}
