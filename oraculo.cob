IDENTIFICATION DIVISION.
       PROGRAM-ID. ORACULO-FILE.

       ENVIRONMENT DIVISION.
       INPUT-OUTPUT SECTION.
       FILE-CONTROL.
           SELECT F-PREGUNTA ASSIGN TO "pregunta.txt"
           ORGANIZATION IS LINE SEQUENTIAL.
           SELECT F-RESPUESTA ASSIGN TO "respuesta.txt"
           ORGANIZATION IS LINE SEQUENTIAL.

       DATA DIVISION.
       FILE SECTION.
       FD  F-PREGUNTA.
       01  REG-PREGUNTA        PIC X(50).
       FD  F-RESPUESTA.
       01  REG-RESPUESTA       PIC X(60).

       WORKING-STORAGE SECTION.
       01  WS-SEMILLA          PIC 9(8).
       01  WS-INDICE           PIC 9(2).
       01  WS-TABLA-RESPUESTAS.
           05 WS-R             PIC X(60) OCCURS 10 TIMES.

       PROCEDURE DIVISION.
       INICIO.
           *> Inicializar respuestas
           MOVE "El compilador detecta un futuro brillante." TO WS-R(1)
           MOVE "Error 404: Destino no encontrado."         TO WS-R(2)
           MOVE "Las estrellas dicen que sí, pero con cautela." TO WS-R(3)
           MOVE "Consulta de nuevo tras un ciclo de café." TO WS-R(4)
           MOVE "Los registros indican un éxito rotundo."   TO WS-R(5)
           MOVE "No cuentes con ello en este ciclo de CPU." TO WS-R(6)
           MOVE "Es tan probable como un código sin bugs." TO WS-R(7)
           MOVE "Sigue tu instinto, el algoritmo te apoya." TO WS-R(8)
           MOVE "Mejor no te lo digo ahora, daría un ABEND." TO WS-R(9)
           MOVE "Definitivamente... tal vez."               TO WS-R(10)

           *> Generar índice aleatorio
           ACCEPT WS-SEMILLA FROM TIME
           COMPUTE WS-INDICE = FUNCTION MOD(FUNCTION RANDOM(WS-SEMILLA) * 100, 10) + 1

           *> Escribir la respuesta en el archivo físico
           OPEN OUTPUT F-RESPUESTA
           MOVE WS-R(WS-INDICE) TO REG-RESPUESTA
           WRITE REG-RESPUESTA
           CLOSE F-RESPUESTA

           STOP RUN.
           