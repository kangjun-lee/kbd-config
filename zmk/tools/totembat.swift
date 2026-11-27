// Reads the BLE Battery Level (0x2A19) of a connected TOTEM over CoreBluetooth.
// macOS does not surface battery levels of non-Apple BLE keyboards, so this asks the keyboard directly.
// Each Battery Service is printed in order: the central (left) first, then any proxied peripherals
// (CONFIG_ZMK_SPLIT_BLE_CENTRAL_BATTERY_LEVEL_PROXY).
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
        pending += chars.count - 1
        for ch in chars { p.readValue(for: ch) }
        finishIfDone()
    }

    func peripheral(_ p: CBPeripheral, didUpdateValueFor ch: CBCharacteristic, error: Error?) {
        if let error {
            print("\(p.name ?? "?"): read failed: \(error.localizedDescription)")
        } else if let level = ch.value?.first {
            print("\(p.name ?? "?"): \(level)%")
        }
        pending -= 1
        finishIfDone()
    }

    func finishIfDone() {
        if pending <= 0 { exit(0) }
    }
}

func fail(_ message: String, _ code: Int32) -> Never {
    FileHandle.standardError.write((message + "\n").data(using: .utf8)!)
    exit(code)
}

let reader = Reader()
DispatchQueue.main.asyncAfter(deadline: .now() + 15) { fail("timed out", 3) }
RunLoop.main.run()
