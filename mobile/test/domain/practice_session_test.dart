import 'dart:math' as math;

import 'package:flutter_test/flutter_test.dart';
import 'package:music_app/domain/attempt_outcome.dart';
import 'package:music_app/domain/note.dart';
import 'package:music_app/domain/practice_session.dart';

void main() {
  group('ExerciseResult.fromDetection', () {
    test('fills in the detected note and cents offset', () {
      final result = ExerciseResult.fromDetection(
        requested: Note.parse('A4'),
        detectedHz: 445,
        outcome: AttemptOutcome.correct,
        attempts: 1,
        duration: const Duration(seconds: 2),
      );

      expect(result.detectedNote, Note.parse('A4'));
      expect(result.detectedFrequencyHz, 445);
      expect(result.centsOffset, closeTo(19.56, 0.01));
    });

    test('leaves detection fields empty when nothing was heard', () {
      final result = ExerciseResult.fromDetection(
        requested: Note.parse('E2'),
        detectedHz: null,
        outcome: AttemptOutcome.unrecognized,
        attempts: 3,
        duration: const Duration(seconds: 6),
      );

      expect(result.detectedNote, isNull);
      expect(result.detectedFrequencyHz, isNull);
      expect(result.centsOffset, isNull);
    });
  });

  group('newClientSessionId', () {
    test('is a version 4 UUID the backend can parse', () {
      final uuid = RegExp(
        r'^[0-9a-f]{8}-[0-9a-f]{4}-4[0-9a-f]{3}-[89ab][0-9a-f]{3}-[0-9a-f]{12}$',
      );
      for (var i = 0; i < 100; i++) {
        expect(newClientSessionId(), matches(uuid));
      }
    });

    test('is different every time', () {
      final ids = {for (var i = 0; i < 1000; i++) newClientSessionId()};
      expect(ids, hasLength(1000));
    });

    test('is repeatable with a seeded random, for tests', () {
      expect(
        newClientSessionId(math.Random(1)),
        newClientSessionId(math.Random(1)),
      );
    });
  });
}
