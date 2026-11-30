import 'package:music_app/domain/practice_session.dart';
import 'package:music_app/domain/session_sync.dart';

/// Keeps the upload queue in memory. Used in tests and until on-device storage
/// is added; queued sessions are lost when the app closes.
class InMemoryPendingSessionStore implements PendingSessionStore {
  final List<PracticeSession> _queue = [];

  @override
  Future<List<PracticeSession>> pending() async => List.unmodifiable(_queue);

  @override
  Future<void> add(PracticeSession session) async {
    if (_queue.every((s) => s.clientSessionId != session.clientSessionId)) {
      _queue.add(session);
    }
  }

  @override
  Future<void> remove(String clientSessionId) async {
    _queue.removeWhere((s) => s.clientSessionId == clientSessionId);
  }
}
