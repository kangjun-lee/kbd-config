// Reads the BLE Battery Level (0x2A19) of a connected TOTEM over CoreBluetooth.
// macOS does not surface battery levels of non-Apple BLE keyboards, so this asks the keyboard directly.
// The central's own Battery Service comes first (L); ZMK's proxy service for the right half follows (R,
// CONFIG_ZMK_SPLIT_BLE_CENTRAL_BATTERY_LEVEL_PROXY). Reads complete out of order, so lines print at the end.
import CoreBluetooth
import Foundation

let batteryService = CBUUID(string: "180F")
let batteryLevel = CBUUID(string: "2A19")
let hidService = CBUUID(string: "1812")
let nameFilter = CommandLine.arguments.dropFirst().first ?? "TOTEM"

final class Reader: NSObject, CBCentralManagerDelegate, CBPeripheralDelegate {
    var central: CBCentralManager!
    var peripherals: [CBPeripheral] = []
    var pending = 0
    var labels: [CBCharacteristic: (rank: Int, label: String)] = [:]
    var lines: [(rank: Int, text: String)] = []

    override init() {
        super.init()
        central = CBCentralManager(delegate: self, queue: nil)
    }

    func centralManagerDidUpdateState(_ c: CBCentralManager) {
        guard c.state == .poweredOn else { fail("Bluetooth unavailable (state \(c.state.rawValue))", 2) }
        peripherals = c.retrieveConnectedPeripherals(withServices: [batteryService, hidService])
            .filter { ($0.name ?? "").localizedCaseInsensitiveContains(nameFilter) }
        if peripherals.isEmpty { fail("\(nameFilter) is not connected", 1) }
        for p in peripherals {
            p.delegate = self
            c.connect(p)
        }
    }

    func centralManager(_ c: CBCentralManager, didConnect p: CBPeripheral) {
        p.discoverServices([batteryService])
    }

    func peripheral(_ p: CBPeripheral, didDiscoverServices error: Error?) {
        let services = (p.services ?? []).filter { $0.uuid == batteryService }
        if services.isEmpty { fail("\(p.name ?? "?") exposes no Battery Service", 1) }
        pending += services.count
        for s in services { p.discoverCharacteristics([batteryLevel], for: s) }
    }

    func peripheral(_ p: CBPeripheral, didDiscoverCharacteristicsFor s: CBService, error: Error?) {
        let chars = (s.characteristics ?? []).filter { $0.uuid == batteryLevel }
        let services = (p.services ?? []).filter { $0.uuid == batteryService }
        let serviceIndex = services.firstIndex(of: s) ?? 0
        let peripheralIndex = peripherals.firstIndex(of: p) ?? 0
        for (i, ch) in chars.enumerated() {
            labels[ch] = ((peripheralIndex * 16 + serviceIndex) * 16 + i, serviceIndex == 0 ? "L" : "R")
        }
        pending += chars.count - 1
        for ch in chars { p.readValue(for: ch) }
        finishIfDone()
    }

    func peripheral(_ p: CBPeripheral, didUpdateValueFor ch: CBCharacteristic, error: Error?) {
        let (rank, label) = labels[ch] ?? (Int.max, "?")
        let name = p.name ?? "?"
        if let error {
            lines.append((rank, "\(name) \(label): read failed: \(error.localizedDescription)"))
        } else if let level = ch.value?.first {
            lines.append((rank, "\(name) \(label): \(level)%"))
        }
        pending -= 1
        finishIfDone()
    }

    func finishIfDone() {
        guard pending <= 0 else { return }
        for line in lines.sorted(by: { $0.rank < $1.rank }) { print(line.text) }
        exit(0)
    }
}

func fail(_ message: String, _ code: Int32) -> Never {
    FileHandle.standardError.write((message + "\n").data(using: .utf8)!)
    exit(code)
}

let reader = Reader()
DispatchQueue.main.asyncAfter(deadline: .now() + 15) { fail("timed out", 3) }
RunLoop.main.run()
