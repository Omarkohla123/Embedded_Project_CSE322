import 'dart:async';

import 'package:bluetooth_serial_next/bluetooth_serial_next.dart';
import 'package:material_ui/material_ui.dart';

enum LampMode { off, auto, on }

class HomePage extends StatefulWidget {
  const HomePage({super.key, required this.characterAsset});

  final String characterAsset;
  static const door = [
    'assets/door_open.png',
    'assets/door_closed.png',
    'assets/door_open_off.png',
    'assets/door_closed_off.png'
  ];

  static const fire = [
    'assets/fire.png',
    'assets/fire_off.png',
  ];

  
  
  @override
  State<HomePage> createState() => _HomePageState();
}

class _HomePageState extends State<HomePage> {
  final bt = BluetoothSerial.instance;
  BluetoothSerialPort? port;
  StreamSubscription<String>? sub;

  bool connected = false;
  LampMode lampMode = LampMode.off;
  bool plug = false;
  bool? doorOpen;
  bool temp_alarm = false;
  bool fire_alarm = false;
  String temp = '--.-';
  int limit = 30;
  final List<String> log = [];

  Widget buildOpenDoorImage() {
    if (doorOpen == true) return Image.asset(HomePage.door[0], height: 100);
    return Image.asset(HomePage.door[2],height: 100);
  }

  Widget buildClosedDoorImage() {
    if (doorOpen == false) return Image.asset(HomePage.door[1],height: 100);
    return Image.asset(HomePage.door[3],height: 100);
  }

  Widget buildFireImage() {
    if (fire_alarm) return Image.asset(HomePage.fire[0], height: 100);
    return Image.asset(HomePage.fire[1], height: 100);
  }

  Future<void> connect() async {
    try {
      if (!await bt.requestPermissions()) return;
      if (!await bt.requestEnable()) return;
      final devices = await bt.bondedDevices();
      if (!mounted) return;
      if (devices.isEmpty) {
        snack('No paired devices. Pair the HC-05 in phone settings first.');
        return;
      }
      final chosen = await showDialog<BluetoothSerialDevice>(
        context: context,
        builder: (_) => SimpleDialog(
          title: const Text('Choose device'),
          children: [
            for (final d in devices)
              SimpleDialogOption(
                onPressed: () => Navigator.pop(context, d),
                child: Text('${d.name ?? "Unknown"}\n${d.address}'),
              ),
          ],
        ),
      );
      if (chosen == null) return;

      final p = await bt.open(chosen.address);
      port = p;
      sub = p.lines().listen(onLine, onDone: onLost, onError: (_) => onLost());
      setState(() => connected = true);
      send('STATUS?');
    } catch (e) {
      snack('Connection failed: $e');
    }
  }

  void onLost() {
    if (!mounted) return;
    setState(() => connected = false);
    snack('Disconnected');
  }

  Future<void> disconnect() async {
    await sub?.cancel();
    await port?.close();
    port = null;
    if (mounted) setState(() => connected = false);
  }

  void send(String text) {
    if (!connected) return;
    port?.writeText('$text\n');
  }

  void setLampMode(LampMode mode) {
    send(switch (mode) {
      LampMode.off => 'LAMP:0',
      LampMode.auto => 'LAMP:AUTO',
      LampMode.on => 'LAMP:1',
    });
  }

  Future<void> showLimitDialog() async {
    int tempLimit = limit;
    final newLimit = await showDialog<int>(
      context: context,
      builder: (_) => StatefulBuilder(
        builder: (context, setDialogState) => AlertDialog(
          title: Center(child: const Text('Set Limit')),
          content: Row(
            mainAxisSize: MainAxisSize.min,
            mainAxisAlignment: MainAxisAlignment.center,
            children: [
              IconButton(
                icon: const Icon(Icons.remove),
                onPressed: () => setDialogState(() => tempLimit--),
              ),
              Text('$tempLimit °C', style: const TextStyle(fontSize: 20)),
              IconButton(
                icon: const Icon(Icons.add),
                onPressed: () => setDialogState(() => tempLimit++),
              ),
            ],
          ),
          actionsAlignment: MainAxisAlignment.center,
          actions: [
            TextButton(
              onPressed: () => Navigator.pop(context),
              child: const Text('Cancel'),
            ),
            ElevatedButton(
              onPressed: () => Navigator.pop(context, tempLimit),
              child: const Text('Save'),
            ),
          ],
        ),
      ),
    );
    if (!mounted || newLimit == null) return;
    setState(() => limit = newLimit);
    send('LIMIT:$limit');
  }

  void onLine(String line) {
    line = line.trim();
    if (line.startsWith('ACK:')) {
      line = line.substring(4);
    }
    if (line == 'Flame detected') {
      if (!fire_alarm) setState(() => fire_alarm = true);
      return;
    }
    if (line == 'EVACUATED') {
      if (fire_alarm) setState(() => fire_alarm = false);
      return;
    }
    final i = line.indexOf(':');
    if (i < 0) return;
    final key = line.substring(0, i);
    final val = line.substring(i + 1);

    setState(() {
      switch (key) {
        case 'TEMP':
          temp = val;
          break;
        case 'LAMP':
          if (val == 'AUTO') {
            lampMode = LampMode.auto;
          } else {
            lampMode = val == '1' ? LampMode.on : LampMode.off;
          }
          break;
        case 'PLUG':
          plug = val == '1';
          break;
        case 'ALARM':
          temp_alarm = val == '1';
          break;
        case 'LIMIT':
          limit = int.tryParse(val) ?? limit;
          break;
        case 'DOOR':
          final open = val == 'OPEN';
          if (doorOpen != null && doorOpen != open) {
            final t = DateTime.now().toString().substring(0, 19);
            log.insert(0, '$t  ${open ? "OPENED" : "CLOSED"}');
          }
          doorOpen = open;
          break;
      }
    });
  }

  void snack(String m) {
    if (!mounted) return;
    ScaffoldMessenger.of(context).showSnackBar(SnackBar(content: Text(m)));
  }

  @override
  void dispose() {
    sub?.cancel();
    port?.close();
    super.dispose();
  }

  @override
  Widget build(BuildContext context) {
    return Scaffold(
      appBar: AppBar(
        title: const Text('Home Control',style:TextStyle(fontWeight: FontWeight.w700)),
        centerTitle: true,
        actions: [
          Padding(
            padding: const EdgeInsets.all(8),
            child: Image.asset(widget.characterAsset),
          ),
        ],
      ),
      body: ListView(
        padding: const EdgeInsets.all(16),
        children: [
          ElevatedButton(
            onPressed: connected ? disconnect : connect,
            child: Text(connected ? 'Disconnect' : 'Connect to HC-05', style: const TextStyle(color: Colors.blue)),
          ),
          if (temp_alarm)
            Container(
              margin: const EdgeInsets.only(top: 12),
              padding: const EdgeInsets.all(12),
              color: Colors.red,
              child: const Text(
                'ALERT: temperature above limit!',
                style: TextStyle(color: Colors.white, fontSize: 18),
              ),
            ),
            const SizedBox(height: 12),
          if (fire_alarm)
            Container(
              margin: const EdgeInsets.only(top: 12),
              padding: const EdgeInsets.all(12),
              color: Colors.red,
              child: const Text(
                'ALERT: flame detected!',
                style: TextStyle(color: Colors.white, fontSize: 18),
              ),
            ),
          if (fire_alarm) const SizedBox(height: 12),
          Row(
            children: [
              Expanded(
                child: Text('Temperature: $temp °C', style: const TextStyle(fontSize: 20,fontWeight: FontWeight.w500)),
              ),
              ElevatedButton(
                onPressed: connected ? showLimitDialog : null,
                child: const Text('Set Limit', style: TextStyle(color: Colors.orange)),
              ),
            ],
          ),
          Center(child: buildFireImage()),
          ElevatedButton(
            onPressed: connected ? () => send('EVACUATED') : null,
            child: const Text('Reset Fire Alarm', style: TextStyle(color: Colors.red)),
          ),
          Divider(),
          ListTile(
            title: Padding(
              padding: const EdgeInsets.all(5.0),
              child: Center(child: const Text('Lamp',style:TextStyle(fontWeight: FontWeight.w600))),
            ),
            subtitle: SegmentedButton<LampMode>(
              style: SegmentedButton.styleFrom(
                selectedBackgroundColor: const Color.fromARGB(255, 219, 221, 255)
              ),
              segments: const [
                ButtonSegment(value: LampMode.off, label: Text('Off')),
                ButtonSegment(value: LampMode.auto, label: Text('Auto')),
                ButtonSegment(value: LampMode.on, label: Text('On')),
              ],
              showSelectedIcon: false,
              selected: {lampMode},
              onSelectionChanged: connected
                  ? (selection) => setLampMode(selection.first)
                  : null,
              expandedInsets: EdgeInsets.zero,
            ),
          ),
          ListTile(
            title: Padding(
              padding: const EdgeInsets.all(5.0),
              child: Center(child: const Text('Plug',style:TextStyle(fontWeight: FontWeight.w600))),
            ),
            subtitle: SegmentedButton<bool>(
              style: SegmentedButton.styleFrom(
                selectedBackgroundColor: const Color.fromARGB(255, 219, 221, 255)
              ),
              segments: const [
                ButtonSegment(value: false, label: Text('Off')),
                ButtonSegment(value: true, label: Text('On')),
              ],
              selected: {plug},
              showSelectedIcon: false,
              onSelectionChanged: connected
                  ? (selection) => send('PLUG:${selection.first ? 1 : 0}')
                  : null,
              expandedInsets: EdgeInsets.zero,
            ),
          ),
          Divider(),
          Padding(
            padding: const EdgeInsets.only(left: 30, right: 30),
            child: Row(
              children: [
                buildOpenDoorImage(),
                Expanded(child: SizedBox()),
                buildClosedDoorImage(),
              ],
            ),
          ),
          ExpansionTile(
            title: Text('Door log (${log.length})',
                style: const TextStyle(fontSize: 20)),
            children: [
              if (log.isEmpty)
                const ListTile(title: Text('No events yet'))
              else
                for (final event in log) ListTile(title: Text(event)),
            ],
          ),
        ],
      ),
    );
  }
}
