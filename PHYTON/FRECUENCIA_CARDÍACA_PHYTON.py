import os

def evaluar_paciente(nombre, lecturas):
    print(f"\n=== Reporte Médico: {nombre} ===")
    
    # 1. Validación de Taquicardia Sostenida (> 5 lecturas consecutivas > 100)
    taquicardia_detectada = False
    consecutivos = 0
    minuto_inicio = 0
    
    for i in range(len(lecturas)):
        if lecturas[i] > 100:
            if consecutivos == 0:
                minuto_inicio = i + 1
            consecutivos += 1
        else:
            if consecutivos > 5:
                minuto_fin = i
                print(f"⚠️ Taquicardia Sostenida: Detectada entre los minutos {minuto_inicio} y {minuto_fin}.")
                taquicardia_detectada = True
            consecutivos = 0
            
    if consecutivos > 5:
        print(f"⚠️ Taquicardia Sostenida: Detectada entre los minutos {minuto_inicio} y 60.")
        taquicardia_detectada = True

    # 2. Validación de Fatiga por Esfuerzo (+20% últimas 10 vs primeras 10)
    primeros_10 = lecturas[:10]
    ultimos_10 = lecturas[-10:]
    
    prom_primero = sum(primeros_10) / 10
    prom_ultimo = sum(ultimos_10) / 10
    
    fatiga_detectada = False
    if prom_ultimo > (prom_primero * 1.20):
        print(f"⚠️ Fatiga por Esfuerzo: El promedio final ({prom_ultimo:.2f} LPM) superó en más del 20% al inicial ({prom_primero:.2f} LPM).")
        fatiga_detectada = True

    # 3. Condición normal
    if not taquicardia_detectada and not fatiga_detectada:
        print("✅ Paciente sin complicaciones cardíacas.")

def cargar_datos_archivo(nombre_archivo):
    if not os.path.exists(nombre_archivo):
        print(f"❌ Error: El archivo '{nombre_archivo}' no se encuentra en la carpeta.")
        return None
        
    pacientes = {}
    with open(nombre_archivo, "r", encoding="utf-8") as archivo:
        for num_linea, linea in enumerate(archivo, 1):
            linea = linea.strip()
            if not linea:
                continue
                
            partes = linea.split(",")
            nombre = partes[0].strip()
            
            try:
                lecturas = [int(x.strip()) for x in partes[1:] if x.strip()]
                pacientes[nombre] = lecturas
            except ValueError:
                print(f"❌ Error en la línea {num_linea} ({nombre}): Contiene valores no numéricos.")
                
    return pacientes

def main():
    # Nombre fijo del archivo para que no lo pida en consola
    nombre_archivo = "PACIENTES.txt"
    
    while True:
        datos_pacientes = cargar_datos_archivo(nombre_archivo)
        
        if not datos_pacientes:
            print("No se pudo iniciar el detector porque no se encontró PACIENTES.txt.")
            break
            
        print("\n")
        print("     DETECTOR DE ARRITMIA UNMSM    ")
        print("=================================")
        print("Pacientes disponibles:")
        lista_nombres = list(datos_pacientes.keys())
        
        for idx, nombre in enumerate(lista_nombres, 1):
            print(f"{idx}. {nombre}")
            
        try:
            opcion = int(input("\nSeleccione el número del paciente a evaluar: "))
            if 1 <= opcion <= len(lista_nombres):
                nombre_sel = lista_nombres[opcion - 1]
                evaluar_paciente(nombre_sel, datos_pacientes[nombre_sel])
            else:
                print("❌ Opción fuera de rango.")
        except ValueError:
            print("❌ Ingrese solo números válidos.")

        print("\n------------------------------------")
        continuar = input("¿Desea volver a evaluar otro paciente? (S/N): ").strip().upper()
        if continuar != 'S':
            print("Programa finalizado.")
            break

if __name__ == "__main__":
    main()
