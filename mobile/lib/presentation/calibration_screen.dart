import 'package:flutter/material.dart';

class CalibrationScreen extends StatelessWidget {
  const CalibrationScreen({super.key});

  @override
  Widget build(BuildContext context) {
    return Scaffold(
      backgroundColor: const Color(0xFF101414),
      appBar: AppBar(
        backgroundColor: const Color(0xFF101414),
        foregroundColor: const Color(0xFFF5F7F7),
        title: const Text('Calibration'),
      ),
      body: Center(
        child: SingleChildScrollView(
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
                const Icon(
                  Icons.graphic_eq,
                  size: 60,
                  color: Color(0xFF14B8A6),
                ),
                const SizedBox(height: 20),
                const Text(
                  'Calibrate your instrument',
                  textAlign: TextAlign.center,
                  style: TextStyle(
                    color: Color(0xFFF5F7F7),
                    fontSize: 26,
                    fontWeight: FontWeight.bold,
                  ),
                ),
                const SizedBox(height: 12),
                const Text(
                  'Play the reference note shown below.',
                  textAlign: TextAlign.center,
                  style: TextStyle(color: Color(0xFFA7B0AF), fontSize: 15),
                ),
                const SizedBox(height: 24),
                const Text(
                  'A4',
                  style: TextStyle(
                    color: Color(0xFF2DD4BF),
                    fontSize: 82,
                    fontWeight: FontWeight.bold,
                  ),
                ),
                const Text(
                  'Reference frequency: 440 Hz',
                  style: TextStyle(color: Color(0xFFA7B0AF)),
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
                    onPressed: () {},
                    child: const Text('Start Calibration'),
                  ),
                ),
                const SizedBox(height: 12),
                TextButton(
                  onPressed: () {
                    Navigator.pop(context);
                  },
                  child: const Text(
                    'Continue to Practice',
                    style: TextStyle(color: Color(0xFF14B8A6)),
                  ),
                ),
              ],
            ),
          ),
        ),
      ),
    );
  }
}
