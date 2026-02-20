// C++ code - Common Cathode 7-Segment Display with Serial Input


void setup()
{
  DDRD = 0b11111100; // D2–D7 output
  DDRB = 0b00010000; // B4 output (sadece c segmenti için)
  // a=D5, b=D7, c=B4, d=D3, e=D2, f=D4, g=D6
  
  Serial.begin(9600);
  Serial.println("Sayı girin:");
  Serial.println("- 8 yazarsanız 4 gösterilir");
  Serial.println("- 4 yazarsanız 4'ten 0'a geri sayım başlar");
  Serial.println("- 'd' yazarsanız ekran temizlenir");
  PORTB = 0b00011000;
  PORTD = 0b11111100;
}

void loop()
{
  if (Serial.available() > 0)
  {
    String input = Serial.readStringUntil('\n');
    input.trim();
    
    // 'd' komutu - ekranı temizle
    if (input.equalsIgnoreCase("d"))
    {
      clearDisplay();
      Serial.println("Ekran temizlendi.");
      Serial.println("Yeni sayı girin:");
      return;
    }
    
    Serial.print("Girilen: ");
    Serial.println(input);
    
    // Her rakamı/karakteri sırayla işle
    for (int i = 0; i < input.length(); i++)
    {
      char digit = input.charAt(i);
      
      if (digit >= '0' && digit <= '9')
      {
        int num = digit - '0';
        
        // Kural B: 8 yazıldığında 4 göster
        if (num == 8)
        {
          displayDigit(4);
          delay(1000);
        }
        // Kural C: 4 yazıldığında 4'ten 0'a geri sayım
        else if (num == 4)
        {
          countdown();
        }
        // Normal rakamlar
        else
        {
          displayDigit(num);
          delay(1000);
        }
      }
    }
    
    // Tüm segmentleri kapat
    delay(500);
    
    Serial.println("Yeni sayı girin:");
  }
}

void displayDigit(int num)
{
  switch(num)
  {
    case 0: // a,b,c,d,e,f
      PORTB = 0b00010000;
      PORTD = 0b10111100;
      break;
      
    case 1: // b,c
      PORTB = 0b00010000;
      PORTD = 0b10000000;
      break;
      
    case 2: // a,b,d,e,g
      PORTB = 0b00000000;
      PORTD = 0b11101100;
      break;
      
    case 3: // a,b,c,d,g
      PORTB = 0b00010000;
      PORTD = 0b11101000;
      break;
      
    case 4: // b,c,f,g
      PORTB = 0b00010000;
      PORTD = 0b11010000;
      break;
      
    case 5: // a,c,d,f,g
      PORTB = 0b00010000;
      PORTD = 0b01111000;
      break;
      
    case 6: // a,c,d,e,f,g
      PORTB = 0b00010000;
      PORTD = 0b01111100;
      break;
      
    case 7: // a,b,c
      PORTB = 0b00010000;
      PORTD = 0b10100000;
      break;
      
    case 8: // a,b,c,d,e,f,g (tümü)
      PORTB = 0b00010000;
      PORTD = 0b11111100;
      break;
      
    case 9: // a,b,c,d,f,g
      PORTB = 0b00010000;
      PORTD = 0b11111000;
      break;
      
    default:
      clearDisplay();
      break;
  }
}

void countdown()
{
  // 4'ten 0'a geri sayım
  for (int i = 4; i >= 0; i--)
  {
    displayDigit(i);
    delay(1000);
  }
}

void clearDisplay()
{
  // Tüm segmentleri kapat (OFF)
  PORTB = 0b00000000;
  PORTD = 0b00000000;
}
