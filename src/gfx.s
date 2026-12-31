; Picture on top (multicolour bitmap, rows 0-9), text below.
; VIC bank 3:  $C000 picture colours, $C400 text screen,
;              $D000 letters (RAM under I/O), $E000 picture (RAM under KERNAL)
        .export _gfx_init, _gfx_copy, _gfx_on, _gfx_chars
        .segment "BSS"
_gfx_on:    .res 1              ; 1 = show the picture
_gfx_chars: .res 1              ; $D018 for the text part
phase:      .res 1
        .segment "RODATA"
glyphs: .byte $66,$00,$3C,$06,$3E,$66,$3E,$00   ; a"
        .byte $66,$00,$3C,$66,$66,$66,$3C,$00   ; o"
        .byte $66,$00,$66,$66,$66,$66,$3E,$00   ; u"
        .byte $3C,$66,$66,$6C,$66,$66,$6C,$60   ; ss
        .byte $66,$18,$3C,$66,$7E,$66,$66,$00   ; A"
        .byte $66,$3C,$66,$66,$66,$66,$3C,$00   ; O"
        .byte $66,$00,$66,$66,$66,$66,$3C,$00   ; U"
        .segment "CODE"

.proc _gfx_init
        sei
        lda $01
        pha
        lda #$31                ; letters ROM at $D000, RAM (not BASIC) at $A000
        sta $01
        ldx #0
        ldy #$10
rd:     lda $D000,x             ; read ROM, write RAM below
wr:     sta $D000,x
        inx
        bne rd
        inc rd+2
        inc wr+2
        dey
        bne rd
        ldx #55                 ; German letters, normal and reverse
gl:     lda glyphs,x
        sta $D800+$61*8,x
        eor #$FF
        sta $DC00+$61*8,x
        dex
        bpl gl
        pla
        sta $01
        lda $DD00
        and #$FC                ; VIC bank 3
        sta $DD00
        lda #$16
        sta _gfx_chars
        lda #0
        sta _gfx_on
        sta phase
        lda #$7F                ; no timer IRQ, we use the raster
        sta $DC0D
        lda $DC0D
        lda #<irq
        sta $0314
        lda #>irq
        sta $0315
        lda #$1B
        sta $D011
        lda #129
        sta $D012
        lda #1
        sta $D01A
        sta $D019
        cli
        rts
.endproc

.proc irq
        lda $D019
        sta $D019
        lda phase
        bne bottom
        inc phase
        lda #251
        sta $D012
wait:   lda $D012
        cmp #130
        bcc wait
        ldy #8                  ; go to the right border
delay:  dey
        bne delay
        lda #$1B
        ldx #$08
        ldy _gfx_chars
        sta $D011
        stx $D016
        sty $D018
        jmp $EA81               ; short exit
bottom: dec phase
        lda #129
        sta $D012
        lda _gfx_on
        beq done
        lda #$3B
        sta $D011
        lda #$18
        sta $D016
        lda #$08
        sta $D018
done:   jmp $EA31               ; keyboard and clock
.endproc

; colours of the loaded picture: $EC80 -> $C000, $EE10 -> $D800
.proc _gfx_copy
        sei
        lda $01
        pha
        lda #$35                ; RAM instead of KERNAL, I/O stays
        sta $01
        ldx #0
l1:     lda $EC80,x
        sta $C000,x
        lda $EE10,x
        sta $D800,x
        inx
        bne l1
l2:     lda $ED80,x
        sta $C100,x
        lda $EF10,x
        sta $D900,x
        inx
        cpx #144
        bne l2
        pla
        sta $01
        cli
        rts
.endproc
