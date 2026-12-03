import 'dart:async';

import 'package:flutter_test/flutter_test.dart';
import 'package:music_app/application/session_sync_service.dart';
import 'package:music_app/domain/practice_session.dart';
import 'package:music_app/domain/session_sync.dart';
import 'package:music_app/infrastructure/in_memory_pending_session_store.dart';

/// Answers each upload with the next scripted reply; `null` means "no connection".
class FakeUploader implements SessionUploader {
  FakeUploader(this.replies);

  final List<UploadResult?> replies;
  final List<String> uploadedIds = [];

  @override
  Future<UploadResult> upload(PracticeSession session) async {
    uploadedIds.add(session.clientSessionId);
    final reply = replies.removeAt(0);
    if (reply == null) throw const SessionUploadException('offline');
    return reply;
  }
}

PracticeSession session(String id) => PracticeSession(
  clientSessionId: id,
  instrument: 'guitar',
  tuning: 'standard',
  startedAt: DateTime.utc(2026, 10, 28),
  results: const [],
);

void main() {
  late InMemoryPendingSessionStore store;

  setUp(() => store = InMemoryPendingSessionStore());

  test('uploads queued sessions oldest first and empties the queue', () async {
    final uploader = FakeUploader([
      UploadResult.created,
      UploadResult.alreadyStored,
    ]);
    final sync = SessionSyncService(uploader: uploader, store: store);
    await sync.enqueue(session('a'));
    await sync.enqueue(session('b'));

    final report = await sync.syncPending();

    expect(uploader.uploadedIds, ['a', 'b']);
    expect(report.uploaded, 2);
    expect(report.remaining, 0);
    expect(await store.pending(), isEmpty);
  });

  test('stops at the first connection problem and keeps the rest', () async {
    final uploader = FakeUploader([UploadResult.created, null]);
    final sync = SessionSyncService(uploader: uploader, store: store);
    for (final id in ['a', 'b', 'c']) {
      await sync.enqueue(session(id));
    }

    final report = await sync.syncPending();

    expect(uploader.uploadedIds, ['a', 'b']);
    expect(report.uploaded, 1);
    expect(report.remaining, 2);
    expect((await store.pending()).map((s) => s.clientSessionId), ['b', 'c']);
  });

  test('a session the backend rejects is dropped and reported', () async {
    final uploader = FakeUploader([
      UploadResult.rejected,
      UploadResult.created,
    ]);
    final sync = SessionSyncService(uploader: uploader, store: store);
    await sync.enqueue(session('bad'));
    await sync.enqueue(session('good'));

    final report = await sync.syncPending();

    expect(report.rejected, ['bad']);
    expect(report.uploaded, 1);
    expect(await store.pending(), isEmpty);
  });

  test('queueing the same session twice uploads it once', () async {
    final uploader = FakeUploader([UploadResult.created]);
    final sync = SessionSyncService(uploader: uploader, store: store);
    await sync.enqueue(session('a'));
    await sync.enqueue(session('a'));

    await sync.syncPending();

    expect(uploader.uploadedIds, ['a']);
  });

  test('calling sync while one is running does not upload twice', () async {
    final gate = Completer<UploadResult>();
    final uploads = <String>[];
    final sync = SessionSyncService(
      uploader: _GatedUploader(gate, uploads),
      store: store,
    );
    await sync.enqueue(session('a'));

    final first = sync.syncPending();
    final second = sync.syncPending();
    gate.complete(UploadResult.created);

    expect(identical(first, second), isTrue);
    expect((await first).uploaded, 1);
    expect(uploads, ['a']);
  });
}

class _GatedUploader implements SessionUploader {
  _GatedUploader(this.gate, this.uploads);

  final Completer<UploadResult> gate;
  final List<String> uploads;

  @override
  Future<UploadResult> upload(PracticeSession session) {
    uploads.add(session.clientSessionId);
    return gate.future;
  }
}
