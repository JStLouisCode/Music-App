import 'dart:convert';

import 'package:flutter_test/flutter_test.dart';
import 'package:http/http.dart' as http;
import 'package:http/testing.dart';
import 'package:music_app/domain/session_sync.dart';
import 'package:music_app/infrastructure/http_session_uploader.dart';

import 'session_json_test.dart' show sampleSession;

void main() {
  HttpSessionUploader uploaderAnswering(
    int status, {
    void Function(http.Request)? onRequest,
  }) {
    return HttpSessionUploader(
      baseUrl: Uri.parse('https://example.test'),
      client: MockClient((request) async {
        onRequest?.call(request);
        return http.Response('', status);
      }),
    );
  }

  test('posts the session as JSON to /api/sessions', () async {
    late http.Request sent;
    await uploaderAnswering(
      201,
      onRequest: (r) => sent = r,
    ).upload(sampleSession());

    expect(sent.method, 'POST');
    expect(sent.url.toString(), 'https://example.test/api/sessions');
    expect(sent.headers['Content-Type'], startsWith('application/json'));
    expect(
      (jsonDecode(sent.body) as Map)['clientSessionId'],
      sampleSession().clientSessionId,
    );
  });

  test('201 means created, 200 means already stored', () async {
    expect(
      await uploaderAnswering(201).upload(sampleSession()),
      UploadResult.created,
    );
    expect(
      await uploaderAnswering(200).upload(sampleSession()),
      UploadResult.alreadyStored,
    );
  });

  test('400 means the backend rejected the data', () async {
    expect(
      await uploaderAnswering(400).upload(sampleSession()),
      UploadResult.rejected,
    );
  });

  for (final status in [408, 429, 500, 503]) {
    test('$status should be retried later', () {
      expect(
        uploaderAnswering(status).upload(sampleSession()),
        throwsA(isA<SessionUploadException>()),
      );
    });
  }

  test('no connection should be retried later', () {
    final uploader = HttpSessionUploader(
      baseUrl: Uri.parse('https://example.test'),
      client: MockClient((_) => throw http.ClientException('offline')),
    );

    expect(
      uploader.upload(sampleSession()),
      throwsA(isA<SessionUploadException>()),
    );
  });

  test('a backend that never answers times out and is retried later', () {
    final uploader = HttpSessionUploader(
      baseUrl: Uri.parse('https://example.test'),
      timeout: const Duration(milliseconds: 10),
      client: MockClient((_) async {
        await Future<void>.delayed(const Duration(seconds: 1));
        return http.Response('', 201);
      }),
    );

    expect(
      uploader.upload(sampleSession()),
      throwsA(isA<SessionUploadException>()),
    );
  });
}
