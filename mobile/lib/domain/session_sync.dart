import 'package:music_app/domain/practice_session.dart';

/// What the backend did with an uploaded session.
enum UploadResult {
  /// Stored for the first time (HTTP 201).
  created,

  /// Already stored by an earlier upload of the same session (HTTP 200).
  alreadyStored,

  /// The backend refused the data (HTTP 4xx). Sending it again will not help.
  rejected,
}

/// Sends a finished session to the backend. Implemented in `infrastructure/`.
abstract interface class SessionUploader {
  /// Throws [SessionUploadException] when the upload should be retried later
  /// (no connection, timeout, server error).
  Future<UploadResult> upload(PracticeSession session);
}

/// The upload failed for a reason that may go away, so the session should stay queued.
class SessionUploadException implements Exception {
  const SessionUploadException(this.message);

  final String message;

  @override
  String toString() => 'SessionUploadException: $message';
}

/// Sessions that are finished but not yet uploaded. Implemented in `infrastructure/`.
abstract interface class PendingSessionStore {
  /// Oldest first.
  Future<List<PracticeSession>> pending();

  /// Adds [session]; adding one with the same `clientSessionId` again does nothing.
  Future<void> add(PracticeSession session);

  Future<void> remove(String clientSessionId);
}
