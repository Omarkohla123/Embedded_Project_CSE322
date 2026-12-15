import 'dart:math';

import 'package:embedded_code/main_screen.dart';
import 'package:material_ui/material_ui.dart';

class CharacterPage extends StatelessWidget {
  const CharacterPage({super.key});

  static const characters = [
    'assets/A.png',
    'assets/F.png',
    'assets/O.png',
    'assets/N.png',
    'assets/R.png',
  ];

  static const names = [
    'Ali',
    'Fahd',
    'Omar',
    'Noureen',
    'Rawan',
  ];

  @override
  Widget build(BuildContext context) {
    return Scaffold(
      appBar: AppBar(title: const Text('Choose a Character')),
      body: LayoutBuilder(
        builder: (context, constraints) {
          final size = constraints.biggest;
          final radius = min(size.width, size.height) * 0.34;
          final centerX = size.width / 2;
          final centerY = size.height / 2;

          return Stack(
            children: [
              for (var i = 0; i < characters.length; i++)
                Positioned(
                  left:
                      centerX +
                      cos((i * 72 - 90) * pi / 180) * radius - 60,
                  top:
                      centerY +
                      sin((i * 72 - 90) * pi / 180) * radius - 60,
                  child: InkWell(
                    onTap: () => Navigator.push(
                      context,
                      MaterialPageRoute(
                        builder: (_) =>
                            HomePage(characterAsset: characters[i]),
                      ),
                    ),
                    child: Column(
                      children: [
                        SizedBox(
                          width: 120,
                          height: 120,
                          child: Image.asset(characters[i], fit: BoxFit.contain),
                        ),
                        Text(names[i],style: TextStyle(fontWeight: FontWeight.bold),)
                      ],
                    ),
                  ),
                ),
            ],
          );
        },
      ),
    );
  }
}
