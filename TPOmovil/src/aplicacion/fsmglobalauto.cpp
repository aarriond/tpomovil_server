#include <iostream>
using namespace std;

enum class EstadoMotor { APAGADO, ENCENDIDO, FALLA, MANTENIMIENTO };
enum class EstadoTanque { VACIO, MEDIO, LLENO, FALLA };

class Auto {
private:
    EstadoMotor motor;
    EstadoTanque tanque;
    bool encendido;

    // Punteros a funciones para callbacks
    void (*callbackMotor)(EstadoMotor);
    void (*callbackTanque)(EstadoTanque);

    // Funciones estáticas para callbacks
    static void onMotorChange(EstadoMotor nuevoEstado) {
        cout << " El motor cambia a: ";
        switch(nuevoEstado) {
            case EstadoMotor::APAGADO: cout << "APAGADO"; break;
            case EstadoMotor::ENCENDIDO: cout << "ENCENDIDO"; break;
            case EstadoMotor::FALLA: cout << "FALLA"; break;
            case EstadoMotor::MANTENIMIENTO: cout << "MANTENIMIENTO"; break;
        }
        cout << endl;
    }

    static void onTanqueChange(EstadoTanque nuevoEstado) {
        cout << "📢 Tanque cambió a: ";
        switch(nuevoEstado) {
            case EstadoTanque::VACIO: cout << "VACIO"; break;
            case EstadoTanque::MEDIO: cout << "MEDIO"; break;
            case EstadoTanque::LLENO: cout << "LLENO"; break;
            case EstadoTanque::FALLA: cout << "FALLA"; break;
        }
        cout << endl;
    }

    void invocarCallbacks() {
        if (callbackMotor) callbackMotor(motor);
        if (callbackTanque) callbackTanque(tanque);
    }

public:
    Auto(EstadoMotor m, EstadoTanque t) 
        : motor(m), tanque(t), encendido(false) {
        // Asignar callbacks por defecto
        callbackMotor = &onMotorChange;
        callbackTanque = &onTanqueChange;
        verificarEstado();
    }

    // Método para cambiar callbacks dinámicamente
    void setCallbacks(void (*mCallback)(EstadoMotor), void (*tCallback)(EstadoTanque)) {
        callbackMotor = mCallback;
        callbackTanque = tCallback;
    }

    // Métodos para cambiar estados
    void cambiarEstadoMotor(EstadoMotor nuevoEstado) {
        motor = nuevoEstado;
        invocarCallbacks(); // Notificar cambio
        verificarEstado();
    }

    void cambiarEstadoTanque(EstadoTanque nuevoEstado) {
        tanque = nuevoEstado;
        invocarCallbacks();
        verificarEstado();
    }

    // Métodos específicos para acciones comunes
    void encenderMotor() {
        if (motor == EstadoMotor::APAGADO) {
            cambiarEstadoMotor(EstadoMotor::ENCENDIDO);
        } else {
            cout << "El motor ya está encendido o no se puede encender" << endl;
        }
    }

    void apagarMotor() {
        if (motor == EstadoMotor::ENCENDIDO) {
            cambiarEstadoMotor(EstadoMotor::APAGADO);
        } else {
            cout << "motor apagado" << endl;
        }
    }

    void llenarTanque() {
        if (tanque != EstadoTanque::LLENO) {
            cambiarEstadoTanque(EstadoTanque::LLENO);
        } else {
            cout << "tanque lleno" << endl;
        }
    }

    void vaciarTanque() {
        if (tanque != EstadoTanque::VACIO) {
            cambiarEstadoTanque(EstadoTanque::VACIO);
        } else {
            cout << "tanque vacío" << endl;
        }
    }

    void verificarEstado() {
        encendido = (motor == EstadoMotor::ENCENDIDO && 
                    (tanque == EstadoTanque::MEDIO || tanque == EstadoTanque::LLENO));
        
        cout << (encendido ? "encendido" : "apagado") << endl;
    }

    // Método mostrarEstado que faltaba
    void mostrarEstado() {
        cout << "\n=== ESTADO DEL AUTO ===" << endl;
        cout << "Motor: ";
        switch(motor) {
            case EstadoMotor::APAGADO: cout << "APAGADO"; break;
            case EstadoMotor::ENCENDIDO: cout << "ENCENDIDO"; break;
            case EstadoMotor::FALLA: cout << "FALLA"; break;
            case EstadoMotor::MANTENIMIENTO: cout << "MANTENIMIENTO"; break;
        }
        cout << endl;
        
        cout << "Tanque: ";
        switch(tanque) {
            case EstadoTanque::VACIO: cout << "VACIO"; break;
            case EstadoTanque::MEDIO: cout << "MEDIO"; break;
            case EstadoTanque::LLENO: cout << "LLENO"; break;
            case EstadoTanque::FALLA: cout << "FALLA"; break;
        }
        cout << endl;
        
        cout << "Estado: " << (encendido ? "Encendido" : "Apagado") << endl;
        cout << "=====================" << endl;
    }
};

/*int main() {
    // Crear auto con motor apagado y tanque vacio
    Auto auto1(EstadoMotor::APAGADO, EstadoTanque::VACIO);
    auto1.mostrarEstado();
    
    cout << "\n--- Intentando encender ---" << endl;
    auto1.encenderMotor();    // Ahora existe este método
    auto1.llenarTanque();     // Ahora existe este método
    auto1.encenderMotor();    // Intentar encender de nuevo
    auto1.mostrarEstado();
    
    cout << "\n--- Simulando falla ---" << endl;
    auto1.cambiarEstadoMotor(EstadoMotor::FALLA);
    auto1.mostrarEstado();
    
    cout << "\n--- Reparando motor ---" << endl;
    auto1.cambiarEstadoMotor(EstadoMotor::APAGADO);
    auto1.encenderMotor();
    auto1.mostrarEstado();
    
    return 0;
}*/
