import 'package:flutter/material.dart';

class TuningScreen extends StatelessWidget {
  const TuningScreen({super.key});

  @override
  Widget build(BuildContext context) {
    return Scaffold(
      backgroundColor: const Color(0xFF101414),
      appBar: AppBar(
        backgroundColor: const Color(0xFF101414),
        foregroundColor: const Color(0xFFF5F7F7),
        title: const Text('Instrument Tuning'),
      ),
      body: Center(
        child: Container(
          width: 380,
          margin: const EdgeInsets.all(20),
          padding: const EdgeInsets.all(24),
          decoration: BoxDecoration(
            color: const Color(0xFF1A2221),
            borderRadius: BorderRadius.circular(28),
            border: Border.all(color: const Color(0xFF263331)),
          ),
          child: Column(
            mainAxisSize: MainAxisSize.min,
            children: [
              const Icon(Icons.tune, size: 60, color: Color(0xFF14B8A6)),
              const SizedBox(height: 24),
              const Text(
                'Is your instrument tuned?',
                textAlign: TextAlign.center,
                style: TextStyle(
                  color: Color(0xFFF5F7F7),
                  fontSize: 26,
                  fontWeight: FontWeight.bold,
                ),
              ),
              const SizedBox(height: 12),
              const Text(
                'A tuned instrument helps ensure accurate pitch detection.',
                textAlign: TextAlign.center,
                style: TextStyle(color: Color(0xFFA7B0AF), fontSize: 15),
              ),
              const SizedBox(height: 28),
              SizedBox(
                width: double.infinity,
                child: ElevatedButton(
                  style: ElevatedButton.styleFrom(
                    backgroundColor: const Color(0xFF14B8A6),
                    foregroundColor: const Color(0xFF081312),
                    padding: const EdgeInsets.all(16),
                  ),
                  onPressed: () {
                    Navigator.pop(context, true);
                  },
                  child: const Text('Yes, it is tuned'),
                ),
              ),
              const SizedBox(height: 12),
              SizedBox(
                width: double.infinity,
                child: OutlinedButton(
                  style: OutlinedButton.styleFrom(
                    foregroundColor: const Color(0xFF14B8A6),
                    padding: const EdgeInsets.all(16),
                  ),
                  onPressed: () {
                    Navigator.pop(context, false);
                  },
                  child: const Text('No, calibrate my instrument'),
                ),
              ),
            ],
          ),
        ),
      ),
    );
  }
}
