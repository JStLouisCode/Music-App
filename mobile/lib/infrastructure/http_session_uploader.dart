import 'dart:async';
import 'dart:convert';

import 'package:http/http.dart' as http;
import 'package:music_app/domain/practice_session.dart';
import 'package:music_app/domain/session_sync.dart';
import 'package:music_app/infrastructure/session_json.dart';

/// Uploads sessions to the Spring Boot backend: `POST {baseUrl}/api/sessions`.
class HttpSessionUploader implements SessionUploader {
  /// [baseUrl] is the backend root, e.g. `https://<app>.azurewebsites.net`, or
  /// `http://10.0.2.2:8080` for a backend on your computer seen from the Android emulator.
  HttpSessionUploader({
    required Uri baseUrl,
    http.Client? client,
    this.timeout = const Duration(seconds: 15),
  }) : _endpoint = baseUrl.resolve('/api/sessions'),
       _client = client ?? http.Client();

  final Uri _endpoint;
  final http.Client _client;
  final Duration timeout;

  @override
  Future<UploadResult> upload(PracticeSession session) async {
    final http.Response response;
    try {
      response = await _client
          .post(
            _endpoint,
            headers: const {'Content-Type': 'application/json'},
            body: jsonEncode(sessionToJson(session)),
          )
          .timeout(timeout);
    } on TimeoutException {
      throw const SessionUploadException('backend did not answer in time');
    } on http.ClientException catch (e) {
      throw SessionUploadException('could not reach backend: ${e.message}');
    }

    final status = response.statusCode;
    if (status == 201) return UploadResult.created;
    if (status == 200) return UploadResult.alreadyStored;
    // 408 and 429 mean "try again later"; other 4xx mean the data itself is wrong.
    if (status >= 400 && status < 500 && status != 408 && status != 429) {
      return UploadResult.rejected;
    }
    throw SessionUploadException('backend answered HTTP $status');
  }
}
