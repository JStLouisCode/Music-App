import 'package:flutter/material.dart';

class InstrumentSelectionScreen extends StatelessWidget {
  const InstrumentSelectionScreen({super.key});

  @override
  Widget build(BuildContext context) {
    final instruments = ['Guitar', 'Piano', 'Clarinet', 'Violin'];

    return Scaffold(
      backgroundColor: const Color(0xFF101414),
      appBar: AppBar(
        backgroundColor: const Color(0xFF101414),
        foregroundColor: const Color(0xFFF5F7F7),
        title: const Text('Select Instrument'),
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
              crossAxisAlignment: CrossAxisAlignment.start,
              children: [
                const Text(
                  'Choose your instrument',
                  style: TextStyle(
                    color: Color(0xFFF5F7F7),
                    fontSize: 26,
                    fontWeight: FontWeight.bold,
                  ),
                ),
                const SizedBox(height: 8),
                const Text(
                  'Select the instrument you want to practice.',
                  style: TextStyle(color: Color(0xFFA7B0AF), fontSize: 15),
                ),
                const SizedBox(height: 24),
                for (final instrument in instruments)
                  Padding(
                    padding: const EdgeInsets.only(bottom: 12),
                    child: ListTile(
                      tileColor: const Color(0xFF163C38),
                      shape: RoundedRectangleBorder(
                        borderRadius: BorderRadius.circular(16),
                      ),
                      leading: const Icon(
                        Icons.music_note,
                        color: Color(0xFF14B8A6),
                      ),
                      title: Text(
                        instrument,
                        style: const TextStyle(
                          color: Color(0xFFF5F7F7),
                          fontWeight: FontWeight.w600,
                        ),
                      ),
                      trailing: const Icon(
                        Icons.chevron_right,
                        color: Color(0xFF14B8A6),
                      ),
                      onTap: () {
                        Navigator.pop(context, instrument);
                      },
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
