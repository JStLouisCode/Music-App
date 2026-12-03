import 'package:music_app/domain/practice_session.dart';
import 'package:music_app/domain/session_sync.dart';

/// Outcome of one [SessionSyncService.syncPending] run.
class SyncReport {
  const SyncReport({
    required this.uploaded,
    required this.rejected,
    required this.remaining,
  });

  /// Sessions the backend now has (newly created or already stored).
  final int uploaded;

  /// Sessions the backend refused; they were dropped from the queue.
  final List<String> rejected;

  /// Sessions still queued because the backend could not be reached.
  final int remaining;
}

/// Keeps finished sessions in a queue and uploads them when the backend is reachable.
///
/// Sessions are saved locally first, so practice works offline. Retrying is safe:
/// the backend recognizes a session it already has by its `clientSessionId`.
class SessionSyncService {
  SessionSyncService({
    required SessionUploader uploader,
    required PendingSessionStore store,
  }) : _uploader = uploader,
       _store = store;

  final SessionUploader _uploader;
  final PendingSessionStore _store;
  Future<SyncReport>? _running;

  /// Call when a practice session ends.
  Future<void> enqueue(PracticeSession session) => _store.add(session);

  /// Uploads queued sessions, oldest first, and stops at the first connection
  /// problem so the rest wait for the next attempt. If a sync is already running,
  /// returns that one instead of starting a second.
  Future<SyncReport> syncPending() {
    return _running ??= _sync().whenComplete(() => _running = null);
  }

  Future<SyncReport> _sync() async {
    final queue = await _store.pending();
    var uploaded = 0;
    final rejected = <String>[];
    for (final session in queue) {
      final UploadResult result;
      try {
        result = await _uploader.upload(session);
      } on SessionUploadException {
        break;
      }
      await _store.remove(session.clientSessionId);
      if (result == UploadResult.rejected) {
        rejected.add(session.clientSessionId);
      } else {
        uploaded++;
      }
    }
    return SyncReport(
      uploaded: uploaded,
      rejected: rejected,
      remaining: queue.length - uploaded - rejected.length,
    );
  }
}
