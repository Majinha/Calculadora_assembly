/* ====================================================
   AVR Assembly - Soma de números FP16 (Half Precision)
   Arquivo: fp16_soma.asm
   Microcontrolador: ATmega328P
   ==================================================== */

.include "m328pdef.inc"

/* ====================================================
   DEFINIÇÕES E CONSTANTES
   ==================================================== */
.equ FP16_SIGN_MASK     = 0x80      /* Máscara para bit de sinal (bit 15) */
.equ FP16_EXP_MASK_HIGH = 0x7C      /* Máscara para expoente parte alta */
.equ FP16_EXP_MASK_LOW  = 0x00      /* Máscara para expoente parte baixa */
.equ FP16_MANT_MASK_HIGH = 0x03     /* Máscara para mantissa parte alta */
.equ FP16_MANT_MASK_LOW = 0xFF      /* Máscara para mantissa parte baixa */
.equ FP16_BIAS          = 15        /* Bias do expoente FP16 */

/* ====================================================
   SEÇÃO DE DADOS
   ==================================================== */
.dseg
.org SRAM_START

/* Simulando dados do arquivo cert.txt */
/* Número 1: 1.5 = 0x3E00 = 0 01111 1000000000 */
fp16_data1: .byte 0x00, 0x3E       /* LSB, MSB */

/* Número 2: 2.25 = 0x4080 = 0 10000 0010000000 */
fp16_data2: .byte 0x80, 0x40       /* LSB, MSB */

/* Variáveis temporárias para campos extraídos */
sign_A:     .byte 1                 /* Sinal do número A */
exp_A:      .byte 1                 /* Expoente do número A */
mant_A_low: .byte 1                 /* Mantissa A (byte baixo) */
mant_A_high:.byte 1                 /* Mantissa A (byte alto) */

sign_B:     .byte 1                 /* Sinal do número B */
exp_B:      .byte 1                 /* Expoente do número B */
mant_B_low: .byte 1                 /* Mantissa B (byte baixo) */
mant_B_high:.byte 1                 /* Mantissa B (byte alto) */

/* ====================================================
   SEÇÃO DE CÓDIGO
   ==================================================== */
.cseg
.org 0x0000

/* Vetor de reset */
rjmp main

/* ====================================================
   PROGRAMA PRINCIPAL
   ==================================================== */
main:
    /* --- Inicializar sistema --- */
    ldi r16, low(RAMEND)
    out SPL, r16
     r16, high(RAMEND)
    OUT SPH, r16
    
    /* --- Carregar números FP16 dos dados --- */
    rcall load_fp16_numbers
    
    /* --- Extrair campos dos números --- */
    rcall extract_fp16_fields
    
    /* --- Alinhar expoentes --- */
    rcall align_exponents
    
    /* --- Somar mantissas --- */
    rcall add_mantissas
    
    /* --- Normalizar resultado --- */
    rcall normalize_result
    
    /* --- Reempacotar resultado --- */
    rcall repack_fp16
    
    /* Loop infinito */
main_loop:
    rjmp main_loop

/* ====================================================
   FUNÇÃO: Carregar números FP16 do arquivo simulado
   Entradas: Nenhuma
   Saídas: 
     R0 = byte baixo A, R1 = byte alto A
     R2 = byte baixo B, R3 = byte alto B
   ==================================================== */
load_fp16_numbers:
    /* Carregar primeiro número (1.5) */
    ldi ZL, low(fp16_data1)
    ldi ZH, high(fp16_data1)
    ld r0, Z+                       /* R0 = 0x00 (LSB) */
    ld r1, Z                        /* R1 = 0x3E (MSB) */
    
    /* Carregar segundo número (2.25) */
    ldi ZL, low(fp16_data2)
    ldi ZH, high(fp16_data2)
    ld r2, Z+                       /* R2 = 0x80 (LSB) */
    ld r3, Z                        /* R3 = 0x40 (MSB) */
    
    ret

/* ====================================================
   FUNÇÃO: Extrair campos FP16 (sinal, expoente, mantissa)
   Entradas: R0:R1 = A, R2:R3 = B
   Saídas: Campos armazenados na SRAM
   ==================================================== */
extract_fp16_fields:
    /* --- Extrair campos do número A --- */
    
    /* Extrair sinal A (bit 15) */
    mov r16, r1                     /* Copiar MSB */
    andi r16, FP16_SIGN_MASK       /* Isolar bit de sinal */
    lsr r16                         /* Deslocar para posição 0 */
    lsr r16
    lsr r16
    lsr r16
    lsr r16
    lsr r16
    lsr r16                         /* 7 shifts para direita */
    sts sign_A, r16                 /* Armazenar sinal A */
    
    /* Extrair expoente A (bits 14-10) */
    mov r16, r1                     /* Copiar MSB */
    andi r16, FP16_EXP_MASK_HIGH   /* Isolar bits do expoente */
    lsr r16                         /* Deslocar para posição correta */
    lsr r16                         /* bits 14-10 → posições 4-0 */
    sts exp_A, r16                  /* Armazenar expoente A */
    
    /* Extrair mantissa A (bits 9-0) */
    mov r16, r1                     /* MSB da mantissa */
    andi r16, FP16_MANT_MASK_HIGH  /* Isolar bits 9-8 */
    sts mant_A_high, r16            /* Armazenar MSB mantissa A */
    sts mant_A_low, r0              /* Armazenar LSB mantissa A */
    
    /* --- Extrair campos do número B --- */
    
    /* Extrair sinal B (bit 15) */
    mov r17, r3                     /* Copiar MSB */
    andi r17, FP16_SIGN_MASK       /* Isolar bit de sinal */
    lsr r17                         /* 7 shifts para direita */
    lsr r17
    lsr r17
    lsr r17
    lsr r17
    lsr r17
    lsr r17
    sts sign_B, r17                 /* Armazenar sinal B */
    
    /* Extrair expoente B (bits 14-10) */
    mov r17, r3                     /* Copiar MSB */
    andi r17, FP16_EXP_MASK_HIGH   /* Isolar bits do expoente */
    lsr r17                         /* Deslocar para posição correta */
    lsr r17
    sts exp_B, r17                  /* Armazenar expoente B */
    
    /* Extrair mantissa B (bits 9-0) */
    mov r17, r3                     /* MSB da mantissa */
    andi r17, FP16_MANT_MASK_HIGH  /* Isolar bits 9-8 */
    sts mant_B_high, r17            /* Armazenar MSB mantissa B */
    sts mant_B_low, r2              /* Armazenar LSB mantissa B */
    
    ret

/* ====================================================
   FUNÇÃO: Alinhar expoentes (usar o maior)
   Entradas: Campos extraídos na SRAM
   Saídas: Mantissas alinhadas, expoente comum
   ==================================================== */
align_exponents:
    /* Comparar expoentes */
    lds r16, exp_A                  /* Carregar expoente A */
    lds r17, exp_B                  /* Carregar expoente B */
    
    cp r16, r17                     /* Comparar exp_A com exp_B */
    brge exp_A_maior_ou_igual      /* Se A >= B, pular */
    
    /* Caso: exp_B > exp_A */
    /* Calcular diferença e deslocar mantissa A */
    sub r17, r16                    /* r17 = exp_B - exp_A */
    rjmp shift_mantissa_A
    
exp_A_maior_ou_igual:
    /* Caso: exp_A >= exp_B */
    /* Calcular diferença e deslocar mantissa B */
    sub r16, r17                    /* r16 = exp_A - exp_B */
    mov r17, r16                    /* r17 = diferença */
    
    /* TODO: Implementar deslocamento da mantissa menor */
    /* Por enquanto, usar expoente maior como referência */
    
shift_mantissa_A:
    /* TODO: Implementar deslocamento à direita da mantissa A */
    /* Usar r17 como contador de shifts */
    
    ret

/* ====================================================
   FUNÇÃO: Somar mantissas considerando sinais
   Entradas: Mantissas alinhadas
   Saídas: Resultado da soma
   ==================================================== */
add_mantissas:
    /* TODO: Implementar soma/subtração baseada nos sinais */
    /* Se sinais iguais: somar mantissas */
    /* Se sinais diferentes: subtrair mantissas */
    
    ret

/* ====================================================
   FUNÇÃO: Normalizar resultado
   Entradas: Resultado da soma
   Saídas: Resultado normalizado
   ==================================================== */
normalize_result:
    /* TODO: Implementar normalização */
    /* Se resultado >= 2.0: shift right e exp++ */
    /* Se resultado < 1.0: shift left e exp-- */
    
    ret

/* ====================================================
   FUNÇÃO: Reempacotar resultado em FP16
   Entradas: Campos normalizados
   Saídas: R4 = byte baixo, R5 = byte alto
   ==================================================== */
repack_fp16:
    /* TODO: Implementar reempacotamento */
    /* Montar: sinal | expoente | mantissa */
    /* Dividir em R4 (LSB) e R5 (MSB) */
    
    ret

/* ====================================================
   ESTADO ATUAL DOS REGISTRADORES APÓS CARREGAMENTO:
   ====================================================
   R0 = 0x00 (byte baixo de 1.5)
   R1 = 0x3E (byte alto de 1.5)  
   R2 = 0x80 (byte baixo de 2.25)
   R3 = 0x40 (byte alto de 2.25)

   Após extração, na SRAM:
   sign_A = 0, exp_A = 15, mant_A = 0x200 (com bit implícito)
   sign_B = 0, exp_B = 16, mant_B = 0x400 (com bit implícito)
   ==================================================== */