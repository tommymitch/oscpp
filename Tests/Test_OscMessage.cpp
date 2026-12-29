#include "doctest.h"
#include <OscMessage.h>

//======================================================================
// /oscillator/4/frequency with one float argument (440.0)
uint8_t oscMessageExample1[32] = {
    0x2f, 0x6f, 0x73, 0x63,
    0x69, 0x6c, 0x6c, 0x61,
    0x74, 0x6f, 0x72, 0x2f,
    0x34, 0x2f, 0x66, 0x72,
    0x65, 0x71, 0x75, 0x65,
    0x6e, 0x63, 0x79, 0x00,
    0x2c, 0x66, 0x00, 0x00,
    0x43, 0xdc, 0x00, 0x00
};

//======================================================================
// /foo with 5 different argument types
uint8_t oscMessageExample2[40] = {
    0x2f, 0x66, 0x6f, 0x6f,
    0x00, 0x00, 0x00, 0x00,
    0x2c, 0x69, 0x69, 0x73,
    0x66, 0x66, 0x00, 0x00,
    0x00, 0x00, 0x03, 0xe8,
    0xff, 0xff, 0xff, 0xff,
    0x68, 0x65, 0x6c, 0x6c,
    0x6f, 0x00, 0x00, 0x00,
    0x3f, 0x9d, 0xf3, 0xb6,
    0x40, 0xb5, 0xb2, 0x2d
};

//=============================================================
TEST_SUITE ("OscMessageCreationTests")
{
    //======================================================================
    TEST_CASE ("OscMessageCreationTest1")
    {
        OscMessage m1 ("/oscillator/4/frequency");
        m1.addFloat32 (440.f);
        
        CHECK_EQ (m1.getNumberOfArguments(), 1);
        
        char contents[1024];
        const size_t bytesWritten = m1.encode (contents, 1024);
        
        CHECK_EQ (bytesWritten, 32);
        CHECK_EQ (m1.getEncodedSize(), 32);
        
        for (int i = 0; i < 32; i++)
            CHECK_EQ ((uint8_t)contents[i], oscMessageExample1[i]);
            
        OscMessage m2 = OscMessage::createFromEncodedData (contents, 32);
            
        CHECK_EQ (m2.getNumberOfArguments(), 1);
        CHECK_EQ (m2[0].getType(), OscArgument::Float32TypeTag);
        CHECK_EQ (m2[0].getFloat32(), 440.f);
            
        OscMessage m3 = OscMessage::createFromEncodedData ((char*)oscMessageExample1, sizeof (oscMessageExample1));
        
        CHECK_EQ (m3.getNumberOfArguments(), 1);
        CHECK_EQ (m3[0].getType(), OscArgument::Float32TypeTag);
        CHECK_EQ (m3[0].getFloat32(), 440.f);

    }

    //======================================================================
    TEST_CASE ("OscMessageCreationTest2")
    {
        OscMessage m ("/foo");
        m.addInt32 (1000);
        m.addInt32 (-1);
        m.addString ("hello");
        m.addFloat32 (1.234);
        m.addFloat32 (5.678);
        
        CHECK_EQ (m.getNumberOfArguments(), 5);
        
        char contents[1024];
        const size_t bytesWritten = m.encode (contents, 1024);
        CHECK_EQ (bytesWritten, 40);
        CHECK_EQ (m.getEncodedSize(), 40);
        
        for (int i = 0; i < 40; i++)
            CHECK_EQ ((uint8_t)contents[i], oscMessageExample2[i]);
    }

    TEST_CASE ("OscMessageCreationTest3")
    {
        {
            char data[] = {'\0'};// empty message?
            OscMessage m = OscMessage::createFromEncodedData (data, 0);
            CHECK_EQ (m.isValid(), false);
            CHECK_EQ (m.isEmpty(), true);
        }
        
        {
            char data[] = {'/','t'};// invalid length not null terminated
            OscMessage m = OscMessage::createFromEncodedData (data, sizeof (data));
            CHECK_EQ (m.isValid(), false);
            CHECK_EQ (m.isEmpty(), true);
        }
        
        {
            char data[] = {'/','t','e','s'};// address not null teminated
            OscMessage m = OscMessage::createFromEncodedData (data, sizeof (data));
            CHECK_EQ (m.isValid(), false);
            CHECK_EQ (m.isEmpty(), true);
        }
        
        {
            char data[] = {'/','t','e','\0'};// address and null with message size 4
            OscMessage m = OscMessage::createFromEncodedData (data, sizeof (data));
            CHECK_EQ (m.isValid(), false);
            CHECK_EQ (m.isEmpty(), true);
        }
        
        {
            
            char data[] = {'/','a','a','a','/','a','a','a','/','a','a','a','/','a','a','a', '/','a','a','a','/','a','a','a','/','a','a','a','/','a','a','a', '/','a','a','a','/','a','a','a','/','a','a','a','/','a','a','a', '/','a','a','a','/','a','a','a','/','a','a','a','/','a','a','a','a','\0','\0','\0'};// address pattern too long @ 65 bytes padded correctly (limit 64)
            OscMessage m = OscMessage::createFromEncodedData (data, sizeof (data));
            CHECK_EQ (m.isValid(), false);
            CHECK_EQ (m.isEmpty(), true);
        }
        
        {
            char data[] = {'/','t','e','s','t','\0','\0','\0'};// missing type tag
            OscMessage m = OscMessage::createFromEncodedData (data, sizeof (data));
            CHECK_EQ (m.isValid(), false);
            CHECK_EQ (m.isEmpty(), true);
        }
        
        {
            char data[] = {'/','t','e','s','t','\0','\0','\0','\0','\0','\0','\0'}; //missing type tag comma
            OscMessage m = OscMessage::createFromEncodedData (data, sizeof (data));
            CHECK_EQ (m.isValid(), false);
            CHECK_EQ (m.isEmpty(), true);
        }
        
        {
            char data[] = {'/','t','e','s','t','\0','\0','\0',',','i','i','i'}; //missing type tag comma
            OscMessage m = OscMessage::createFromEncodedData (data, sizeof (data));
            CHECK_EQ (m.isValid(), false);
            CHECK_EQ (m.isEmpty(), true);
        }
        
        {
            char data[] = {'/','t','e','s','t','\0','\0','\0',',','f','i','\0'}; //missing arguments
            OscMessage m = OscMessage::createFromEncodedData (data, sizeof (data));
            CHECK_EQ (m.isValid(), false);
            CHECK_EQ (m.isEmpty(), true);
        }
        
        {
            char data[] = {'/','t','e','s','t','\0','\0','\0',',','s','\0','\0'}; //missing arguments
            OscMessage m = OscMessage::createFromEncodedData (data, sizeof (data));
            CHECK_EQ (m.isValid(), false);
            CHECK_EQ (m.isEmpty(), true);
        }
        
        {
            char data[] = {'/','t','e','s','t','\0','\0','\0',',','s','\0','\0','h','i','i','i'}; //missing null character
            OscMessage m = OscMessage::createFromEncodedData (data, sizeof (data));
            CHECK_EQ (m.isValid(), false);
            CHECK_EQ (m.isEmpty(), true);
        }
        
        {
            char data[] = {'/','t','e','s','t','\0','\0','\0',',','s','\0','\0','h','i','i','i','\0'}; //not padded correctly
            OscMessage m = OscMessage::createFromEncodedData (data, sizeof (data));
            CHECK_EQ (m.isValid(), false);
            CHECK_EQ (m.isEmpty(), true);
        }
        
        {
            char data[] = {'/','t','e','s','t','\0','\0','\0',',','s','\0','\0','h','i','i','i','\0','\0'}; //not padded correctly
            OscMessage m = OscMessage::createFromEncodedData (data, sizeof (data));
            CHECK_EQ (m.isValid(), false);
            CHECK_EQ (m.isEmpty(), true);
        }
        
        {
            char data[] = {'/','t','e','s','t','\0','\0','\0',',','s','\0','\0','h','i','i','i','\0','\0','\0'}; //not padded correctly
            OscMessage m = OscMessage::createFromEncodedData (data, sizeof (data));
            CHECK_EQ (m.isValid(), false);
            CHECK_EQ (m.isEmpty(), true);
        }
        
        {
            char data[] = {'/','t','e','s','t','\0','\0','\0',',','s','\0','\0','h','i','i','i','\0','\0','\0','\0'}; //fine
            OscMessage m = OscMessage::createFromEncodedData (data, sizeof (data));
            CHECK_EQ (m.isEmpty(), false);
            CHECK_EQ (m[0].isFloat32(), false);
            CHECK_EQ (m[0].isString(), true);
            CHECK_EQ (m[0].getString(), std::string ("hiii"));
        }
        
        {
            // Test int32   /t 10
            char data[] = {0x2F,0x74,0x00,0x00,0x2C,0x69,0x00,0x00,0x00,0x00,0x00,0x0A};
            OscMessage m = OscMessage::createFromEncodedData (data, sizeof (data));
            CHECK_EQ (m.getAddressPattern(), std::string ("/t"));
            CHECK_EQ (m.getNumberOfArguments(), 1);
            CHECK_EQ (m[0].isInt32(), true);
            CHECK_EQ (m[0].getInt32(), 10);
        }
        
        {
            // Test float   /t 10.f
            char data[] = {0x2F,0x74,0x00,0x00,0x2C,0x66,0x00,0x00,0x41,0x20,0x00,0x00};
            OscMessage m = OscMessage::createFromEncodedData (data, sizeof (data));
            CHECK_EQ (m.getAddressPattern(), std::string ("/t"));
            CHECK_EQ (m.getNumberOfArguments(), 1);
            CHECK_EQ (m[0].isInt32(), false);
            CHECK_EQ (m[0].isFloat32(), true);
            CHECK_EQ (m[0].getFloat32(), 10.f);
        }
        
        {
            // Test string   /t Flap
            char data[] = {0x2F,0x74,0x00,0x00,0x2C,0x73,0x00,0x00,0x46,0x6C,0x61,0x70,0x00,0x00,0x00,0x00};
            OscMessage m = OscMessage::createFromEncodedData (data, sizeof (data));
            CHECK_EQ (m.getAddressPattern(), std::string ("/t"));
            CHECK_EQ (m.getNumberOfArguments(), 1);
            CHECK_EQ (m[0].isFloat32(), false);
            CHECK_EQ (m[0].isString(), true);
            CHECK_EQ (m[0].getString(), std::string ("Flap"));
        }
        
        {
            // Test blob   /t blob (containing 5 chars with value 0,1,2,3,4)
            char data[] = {0x2F,0x74,0x00,0x00,0x2C,0x62,0x00,0x00,0x00,0x00,0x00,0x05,0x00,0x01,0x02,0x03,0x04,0x00,0x00,0x00};
            OscMessage m = OscMessage::createFromEncodedData (data, sizeof (data));
            CHECK_EQ (m.getAddressPattern(), std::string ("/t"));
            CHECK_EQ (m.getNumberOfArguments(), 1);
            CHECK_EQ (m[0].isString(), false);
            CHECK_EQ (m[0].isBlob(), true);
            const size_t blobSize = m[0].getBlobSize();
            std::vector<char> blob (blobSize);
            m[0].getBlobData (blob.data());
            for (char n = 0; n < blobSize; n++)
                CHECK_EQ (blob[n], n);
        }
        
        {
            // Test Int64 /t 55
            char data[] = {0x2F,0x74,0x00,0x00,0x2C,0x68,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x37};
            OscMessage m = OscMessage::createFromEncodedData (data, sizeof (data));
            CHECK_EQ (m.getAddressPattern(), std::string ("/t"));
            CHECK_EQ (m.getNumberOfArguments(), 1);
            CHECK_EQ (m[0].isBlob(), false);
            CHECK_EQ (m[0].isInt64(), true);
            CHECK_EQ (m[0].getInt64(), 55);
        }
        
        {
            // Test TimeTag /t 0
            char data[] = {0x2F,0x74,0x00,0x00,0x2C,0x74,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00};
            OscMessage m = OscMessage::createFromEncodedData (data, sizeof (data));
            CHECK_EQ (m.getAddressPattern(), std::string ("/t"));
            CHECK_EQ (m.getNumberOfArguments(), 1);
            CHECK_EQ (m[0].isInt64(), false);
            CHECK_EQ (m[0].isTimeTag(), true);
            CHECK_EQ (m[0].getTimeTag().value, 0);
        }
        
        {
            // Test Float64 /t 2.0
            char data[] = {0x2F,0x74,0x00,0x00,0x2C,0x64,0x00,0x00,0x40,0x00,0x00,0x00,0x00,0x00,0x00,0x00};
            OscMessage m = OscMessage::createFromEncodedData (data, sizeof (data));
            CHECK_EQ (m.getAddressPattern(), std::string ("/t"));
            CHECK_EQ (m.getNumberOfArguments(), 1);
            CHECK_EQ (m[0].isTimeTag(), false);
            CHECK_EQ (m[0].isFloat64(), true);
            CHECK_EQ (m[0].getFloat64(), 2.0);
        }
        
        {
            // Test Alternate String /t "AlternateString"
            char data[] = {0x2F,0x74,0x00,0x00,0x2C,0x53,0x00,0x00,0x41,0x6C,0x74,0x65,0x72,0x6E,0x61,0x74,0x65,0x53,0x74,0x72,0x69,0x6E,0x67,0x00};
            OscMessage m = OscMessage::createFromEncodedData (data, sizeof (data));
            CHECK_EQ (m.getAddressPattern(), std::string ("/t"));
            CHECK_EQ (m.getNumberOfArguments(), 1);
            CHECK_EQ (m[0].isFloat64(), false);
            CHECK_EQ (m[0].isAlternateString(), true);
            CHECK_EQ (m[0].getAlternateString(), std::string ("AlternateString"));
        }
        
        {
            // Test Character String /t 'C'
            char data[] = {0x2F,0x74,0x00,0x00,0x2C,0x63,0x00,0x00,0x00,0x00,0x00,0x43};
            OscMessage m = OscMessage::createFromEncodedData (data, sizeof (data));
            CHECK_EQ (m.getAddressPattern(), std::string ("/t"));
            CHECK_EQ (m.getNumberOfArguments(), 1);
            CHECK_EQ (m[0].isAlternateString(), false);
            CHECK_EQ (m[0].isCharacter(), true);
            CHECK_EQ (m[0].getCharacter(), 'C');
        }
        
        {
            // Test Character RGBA colour /t rgba (with r=64,g=65,b=66,a=67)
            char data[] = {0x2F,0x74,0x00,0x00,0x2C,0x72,0x00,0x00,0x40,0x41,0x42,0x43};
            OscMessage m = OscMessage::createFromEncodedData (data, sizeof (data));
            CHECK_EQ (m.getAddressPattern(), std::string ("/t"));
            CHECK_EQ (m.getNumberOfArguments(), 1);
            CHECK_EQ (m[0].isCharacter(), false);
            CHECK_EQ (m[0].isRgbaColour(), true);
            RgbaColour rgba (m[0].getRgbaColour());
            CHECK_EQ (rgba.red, 64);
            CHECK_EQ (rgba.green, 65);
            CHECK_EQ (rgba.blue, 66);
            CHECK_EQ (rgba.alpha, 67);
        }
        
        {
            // Test MidiMessage /t rgba (with portID=1,status=2,data1=3,data2=4)
            char data[] = {0x2F,0x74,0x00,0x00,0x2C,0x6D,0x00,0x00,0x01,0x02,0x03,0x04};
            OscMessage m = OscMessage::createFromEncodedData (data, sizeof (data));
            CHECK_EQ (m.getAddressPattern(), std::string ("/t"));
            CHECK_EQ (m.getNumberOfArguments(), 1);
            CHECK_EQ (m[0].isRgbaColour(), false);
            CHECK_EQ (m[0].isMidiMessage(), true);
            MidiMessageData midi (m[0].getMidiMessage());
            CHECK_EQ (midi.portID, 1);
            CHECK_EQ (midi.status, 2);
            CHECK_EQ (midi.data1, 3);
            CHECK_EQ (midi.data2, 4);
        }
        
        {
            // Test boolian /t true false
            char data[] = {0x2F,0x74,0x00,0x00,0x2C,0x54,0x46,0x00};
            OscMessage m = OscMessage::createFromEncodedData (data, sizeof (data));
            CHECK_EQ (m.getAddressPattern(), std::string ("/t"));
            CHECK_EQ (m.getNumberOfArguments(), 2);
            CHECK_EQ (m[0].isMidiMessage(), false);
            CHECK_EQ (m[1].isMidiMessage(), false);
            
            CHECK_EQ (m[0].isBool(), true);
            CHECK_EQ (m[0].getBool(), true);
            
            CHECK_EQ (m[1].isBool(), true);
            CHECK_EQ (m[1].getBool(), false);
        }
        
        {
            // Test nil /t nil
            char data[] = {0x2F,0x74,0x00,0x00,0x2C,0x4E,0x00,0x00};
            OscMessage m = OscMessage::createFromEncodedData (data, sizeof (data));
            CHECK_EQ (m.getAddressPattern(), std::string ("/t"));
            CHECK_EQ (m.getNumberOfArguments(), 1);
            CHECK_EQ (m[0].isBool(), false);
            CHECK_EQ (m[0].isNil(), true);

        }
        
        {
            // Test infinitum /t inf
            char data[] = {0x2F,0x74,0x00,0x00,0x2C,0x49,0x00,0x00};
            OscMessage m = OscMessage::createFromEncodedData (data, sizeof (data));
            CHECK_EQ (m.getAddressPattern(), std::string ("/t"));
            CHECK_EQ (m.getNumberOfArguments(), 1);
            CHECK_EQ (m[0].isNil(), false);
            CHECK_EQ (m[0].isInfinitum(), true);
        }
        
        {
            // Test begin array /t [
            char data[] = {0x2F,0x74,0x00,0x00,0x2C,0x5B,0x00,0x00};
            OscMessage m = OscMessage::createFromEncodedData (data, sizeof (data));
            CHECK_EQ (m.getAddressPattern(), std::string ("/t"));
            CHECK_EQ (m.getNumberOfArguments(), 1);
            CHECK_EQ (m[0].isInfinitum(), false);
            CHECK_EQ (m[0].isBeginArray(), true);
        }
        
        {
            // Test end array /t [
            char data[] = {0x2F,0x74,0x00,0x00,0x2C,0x5D,0x00,0x00};
            OscMessage m = OscMessage::createFromEncodedData (data, sizeof (data));
            CHECK_EQ (m.getAddressPattern(), std::string ("/t"));
            CHECK_EQ (m.getNumberOfArguments(), 1);
            CHECK_EQ (m[0].isBeginArray(), false);
            CHECK_EQ (m[0].isEndArray(), true);
        }
        
        {
            // test of all 15 argument types
            // Address /t
            // 0  i = 10
            // 1  f = 10.f
            // 2  s = "Flap"
            // 3  b = 0,1,2,3,4
            // 4  h = 55
            // 5  t = 0
            // 6  d = 2.0
            // 7  S = "AlternateString"
            // 8  c = 'C'
            // 9  r = r = 64, g = 65, b = 66, a 67
            // 10 m = portID = 1, status = 2, data1 = 3, data2 = 4
            // 11 T = true
            // 12 F = false
            // 13 N = Nil
            // 14 I = inf
            // 15 [ = ]
            // 16 ] = [
            char data[] = {0x2F,0x74,0x00,0x00,0x2C,0x69,0x66,0x73,0x62,0x68,0x74,0x64,0x53,0x63,0x72,0x6D,0x54,0x46,0x4E,0x49,0x5B,0x5D,0x00,0x00,0x00,0x00,0x00,0x0A,0x41,0x20,0x00,0x00,0x46,0x6C,0x61,0x70,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x05,0x00,0x01,0x02,0x03,0x04,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x37,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x40,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x41,0x6C,0x74,0x65,0x72,0x6E,0x61,0x74,0x65,0x53,0x74,0x72,0x69,0x6E,0x67,0x00,0x00,0x00,0x00,0x43,0x40,0x41,0x42,0x43,0x01,0x02,0x03,0x04};
            OscMessage m = OscMessage::createFromEncodedData (data, sizeof (data));
            CHECK_EQ (m.getAddressPattern(), std::string ("/t"));
            CHECK_EQ (m[0].getInt32(), 10);
            CHECK_EQ (m[1].getFloat32(), 10.f);
            CHECK_EQ (m[2].getString(), std::string ("Flap"));
            
            const size_t blobSize = m[3].getBlobSize();
            std::vector<char> blob (blobSize);
            m[3].getBlobData (blob.data());
            for (char n = 0; n < blobSize; n++)
                CHECK_EQ (blob[n], n);
            
            CHECK_EQ (m[4].getInt64(), 55);
            CHECK_EQ (m[5].getTimeTag().value, 0);
            CHECK_EQ (m[6].getFloat64(), 2.0);
            CHECK_EQ (m[7].getAlternateString(), std::string ("AlternateString"));
            CHECK_EQ (m[8].getCharacter(), 'C');
            
            RgbaColour rgba (m[9].getRgbaColour());
            CHECK_EQ (rgba.red, 64);
            CHECK_EQ (rgba.green, 65);
            CHECK_EQ (rgba.blue, 66);
            CHECK_EQ (rgba.alpha, 67);
            
            MidiMessageData midi (m[10].getMidiMessage());
            CHECK_EQ (midi.portID, 1);
            CHECK_EQ (midi.status, 2);
            CHECK_EQ (midi.data1, 3);
            CHECK_EQ (midi.data2, 4);
            
            CHECK_EQ (m[11].getBool(), true);
            CHECK_EQ (m[12].getBool(), false);
            CHECK_EQ (m[13].isNil(), true);
            CHECK_EQ (m[14].isInfinitum(), true);
            CHECK_EQ (m[15].isBeginArray(), true);
            CHECK_EQ (m[16].isEndArray(), true);
            
            //check argument string conversion:
            CHECK_EQ (m.getArgumentAsString (0), "10");
            CHECK_EQ (m.getArgumentAsString (1), "10.000000");
            CHECK_EQ (m.getArgumentAsString (2), "Flap");
            CHECK_EQ (m.getArgumentAsString (3), "blob[0x00,0x01,0x02,0x03,0x04]");
            CHECK_EQ (m.getArgumentAsString (4), "55");
            CHECK_EQ (m.getArgumentAsString (5), "0");
            CHECK_EQ (m.getArgumentAsString (6), "2.000000");
            CHECK_EQ (m.getArgumentAsString (7), "AlternateString");
            CHECK_EQ (m.getArgumentAsString (8), "'C'");
            CHECK_EQ (m.getArgumentAsString (9), "rgba[64,65,66,67]");
            CHECK_EQ (m.getArgumentAsString (10), "midi[portID=1,status=2,data1=3,data2=4]");
            CHECK_EQ (m.getArgumentAsString (11), "true");
            CHECK_EQ (m.getArgumentAsString (12), "false");
            CHECK_EQ (m.getArgumentAsString (13), "Nil");
            CHECK_EQ (m.getArgumentAsString (14), "inf");
            CHECK_EQ (m.getArgumentAsString (15), "[");
            CHECK_EQ (m.getArgumentAsString (16), "]");
        }
        
        {
            const char data[] = {   '/','s','e','r','i','a','l','o','s','c','/','d','e','v','i','c','e','\0','\0','\0',',','s','s','i','\0','\0','\0','\0','i','d','\0','\0','n','a','m','e','\0','\0','\0','\0',0,0,8,-82};
            OscMessage m = OscMessage::createFromEncodedData (data, sizeof (data));
            CHECK_EQ (sizeof (data), m.getEncodedSize());
            CHECK_EQ (m.isEmpty(), false);
            CHECK_EQ (m.getAddressPattern(), "/serialosc/device");
            CHECK_EQ (m.getNumberOfArguments(), 3);
            CHECK_EQ (m.getArgumentType (0), OscArgument::StringTypeTag);
            CHECK_EQ (m[0].getString(), "id");
            CHECK_EQ (m.getArgumentType (1), OscArgument::StringTypeTag);
            CHECK_EQ (m[1].getString(), "name");
            CHECK_EQ (m.getArgumentType (2), OscArgument::Int32TypeTag);
            CHECK_EQ (m[2].getInt32(), 2222);
            
            std::vector<char> encodedData (sizeof (data));
            const size_t bytesWritten = m.encode (encodedData.data(), encodedData.size());
            CHECK_EQ (sizeof (data), bytesWritten);
            CHECK_EQ (sizeof (data), encodedData.size());
            CHECK_EQ (sizeof (data), m.getEncodedSize());
            for (int i = 0; i < sizeof (data); i++)
                CHECK_EQ (data[i], encodedData[i]);
        }
        
        {
            char data[] = {0x2F,0x74,0x65,0x73,0x74,0x00,0x00,0x00,0x2C,0x69,0x66,0x73,0x66,0x69,0x73,0x00,0x00,0x00,0x00,0x01,0x40,0x00,0x00,0x00,0x68,0x65,0x6C,0x6C,0x6F,0x00,0x00,0x00,0x40,0x00,0x00,0x00,0x00,0x00,0x00,0x01,0x62,0x79,0x65,0x00};
            OscMessage m = OscMessage::createFromEncodedData (data, sizeof (data));
            CHECK_EQ (sizeof (data), m.getEncodedSize());
            CHECK_EQ (m.isEmpty(), false);
            CHECK_EQ (m.getAddressPattern(), "/test");
            CHECK_EQ (m.getNumberOfArguments(), 6);
            CHECK_EQ (m.getArgumentType (0), OscArgument::Int32TypeTag);
            CHECK_EQ (m[0].getInt32(), 1);
            CHECK_EQ (m.getArgumentType(1), OscArgument::Float32TypeTag);
            CHECK_EQ (m[1].getFloat32(), 2.f);
            CHECK_EQ (m.getArgumentType (2), OscArgument::StringTypeTag);
            CHECK_EQ (m.getArgumentAsString(2), "hello");
            CHECK_EQ (m.getArgumentType(3), OscArgument::Float32TypeTag);
            CHECK_EQ (m[3].getFloat32(), 2.f);
            CHECK_EQ (m.getArgumentType(4), OscArgument::Int32TypeTag);
            CHECK_EQ (m[4].getInt32(), 1);
            CHECK_EQ (m[5].getType(), OscArgument::StringTypeTag);
            CHECK_EQ (m[5].getString(), "bye");
        }
        
        {
            const char data[] = {'/','o','u','t','p','u','t','/','s','e','r','i','a','l','/','w','r','i','t','e','/','1','\0','\0',',','b','\0','\0',0,0,0,8,'H','i',' ','S','e','b','!','!'};
            
            OscMessage m = OscMessage::createFromEncodedData (data, sizeof (data));
            CHECK_EQ (sizeof (data), m.getEncodedSize());
            CHECK_EQ (m.isEmpty(), false);
            CHECK_EQ (m.getAddressPattern(), "/output/serial/write/1");
            CHECK_EQ (m.getNumberOfArguments(), 1);
            CHECK_EQ (m[0].getType(), OscArgument::BlobTypeTag);
            
            const char text[] = "Hi Seb!!";
            CHECK_EQ (m[0].getBlobSize(), sizeof(text) - 1);
            std::vector<char> blob (m[0].getBlobSize(), 0);
            m[0].getBlobData (blob.data());
            for (char n = 0; n < blob.size(); n++)
                CHECK_EQ (blob[n], text[n]);
        }
        
        {   //test blob with size multiple of 8
            const char data[] = {'/','o','u','t','p','u','t','/','s','e','r','i','a','l','/','w','r','i','t','e','/','1','\0','\0',',','b','\0','\0',0,0,0,8,'H','i',' ','S','e','b','!','!'};
            OscMessage m = OscMessage::createFromEncodedData (data, sizeof (data));
            CHECK_EQ (sizeof (data), m.getEncodedSize());
            CHECK_EQ (m.isEmpty(), false);
            CHECK_EQ (m.getAddressPattern(), "/output/serial/write/1");
            CHECK_EQ (m.getNumberOfArguments(), 1);
            CHECK_EQ (m.getArgumentType(0), OscArgument::BlobTypeTag);
            
            const char text[] = "Hi Seb!!";
            CHECK_EQ (m[0].getBlobSize(), sizeof(text) - 1);
            
            std::vector<char> blob (m[0].getBlobSize(), 0);
            m[0].getBlobData (blob.data());
            for (char n = 0; n < blob.size(); n++)
                CHECK_EQ (blob[n], text[n]);
        }
        
        {   //test for blob with padding
            const char data[] = {'/','o','u','t','p','u','t','/','s','e','r','i','a','l','/','w','r','i','t','e','/','1','\0','\0',',','b','\0','\0',0,0,0,9,'H','i',' ','S','e','b','!','!','!','\0','\0','\0'};
            OscMessage m = OscMessage::createFromEncodedData (data, sizeof (data));
            CHECK_EQ (sizeof (data), m.getEncodedSize());
            CHECK_EQ (m.isEmpty(), false);
            CHECK_EQ (m.getAddressPattern(), "/output/serial/write/1");
            CHECK_EQ (m.getNumberOfArguments(), 1);
            CHECK_EQ (m.getArgumentType(0), OscArgument::BlobTypeTag);
            
            const char text[] = "Hi Seb!!!";
            std::vector<char> blob (m[0].getBlobSize(), 0);
            m[0].getBlobData (blob.data());
            for (char n = 0; n < blob.size(); n++)
                CHECK_EQ (blob[n], text[n]);
        }
        
        {   //no argument test
            const char data[] = {'/','t','e','s','t','\0','\0','\0',',','\0','\0','\0'};
            OscMessage m = OscMessage::createFromEncodedData (data, sizeof (data));
            CHECK_EQ (m.isEmpty(), false);
            CHECK_EQ (m.getNumberOfArguments(), 0);
        }
        
        {   //bool argument test with 4 charlen typetag
            const char data[] = {'/','t','e','s','t','\0','\0','\0',',','T','F','\0'};
            OscMessage m = OscMessage::createFromEncodedData (data, sizeof (data));
            CHECK_EQ (sizeof (data), m.getEncodedSize());
            CHECK_EQ (m.isEmpty(), false);
            CHECK_EQ (m.getNumberOfArguments(), 2);
            CHECK_EQ (m[0].isBool(), true);
            CHECK_EQ (m[0].getBool(), true);
            CHECK_EQ (m[1].isBool(), true);
            CHECK_EQ (m[1].getBool(), false);
            
        }
        
        {   //single integer argument test
            const char data[] = {'/','t','e','s','t','\0','\0','\0',',','i','\0','\0',0,0,0,1};
            OscMessage m = OscMessage::createFromEncodedData (data, sizeof (data));
            CHECK_EQ (sizeof (data), m.getEncodedSize());
            CHECK_EQ (m.isEmpty(), false);
            CHECK_EQ (m.getNumberOfArguments(), 1);
            CHECK_EQ (m[0].isInt32(), true);
            CHECK_EQ (m[0].getInt32(), 1);
        }
        
        {   //single float argument test
            const char data[] = {'/','t','e','s','t','\0','\0','\0',',','f','\0','\0',63,-128,0,0};
            OscMessage m = OscMessage::createFromEncodedData (data, sizeof (data));
            CHECK_EQ (sizeof (data), m.getEncodedSize());
            CHECK_EQ (m[0].isFloat32(), true);
            CHECK_EQ (m[0].getFloat32(), 1.f);
        }
        
        {   //single bool argument test
            const char data[] = {'/','t','e','s','t','\0','\0','\0',',','T','\0','\0'};
            OscMessage m = OscMessage::createFromEncodedData (data, sizeof (data));
            CHECK_EQ (sizeof (data), m.getEncodedSize());
            CHECK_EQ (m[0].isBool(), true);
            CHECK_EQ (m[0].getBool(), true);
        }
        
        {   //single bool argument test
            const char data[] = {'/','t','e','s','t','\0','\0','\0',',','F','\0','\0'};
            OscMessage m = OscMessage::createFromEncodedData (data, sizeof (data));
            CHECK_EQ (sizeof (data), m.getEncodedSize());
            CHECK_EQ (m[0].isBool(), true);
            CHECK_EQ (m[0].getBool(), false);
        }
    }

    TEST_CASE ("OscMessageCreationTest4")
    {
        // test of all 15 argument types
        // Address /t
        // 0  i = 10
        // 1  f = 10.f
        // 2  s = "Flap"
        // 3  b = 0,1,2,3,4
        // 4  h = 55
        // 5  t = 0
        // 6  d = 2.0
        // 7  S = "AlternateString"
        // 8  c = 'C'
        // 9  r = r = 64, g = 65, b = 66, a 67
        // 10 m = portID = 1, status = 2, data1 = 3, data2 = 4
        // 11 T = true
        // 12 F = false
        // 13 N = Nil
        // 14 I = inf
        // 15 [ = ]
        // 16 ] = [
        char data[] = {0x2F,0x74,0x00,0x00,0x2C,0x69,0x66,0x73,0x62,0x68,0x74,0x64,0x53,0x63,0x72,0x6D,0x54,0x46,0x4E,0x49,0x5B,0x5D,0x00,0x00,0x00,0x00,0x00,0x0A,0x41,0x20,0x00,0x00,0x46,0x6C,0x61,0x70,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x05,0x00,0x01,0x02,0x03,0x04,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x37,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x40,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x41,0x6C,0x74,0x65,0x72,0x6E,0x61,0x74,0x65,0x53,0x74,0x72,0x69,0x6E,0x67,0x00,0x00,0x00,0x00,0x43,0x40,0x41,0x42,0x43,0x01,0x02,0x03,0x04};
            OscMessage m = OscMessage::createFromEncodedData (data, sizeof (data));
        
        //create copy
        {
            OscMessage copy (m);
            
            CHECK_EQ (copy.getAddressPattern(), std::string ("/t"));
            CHECK_EQ (copy[0].getInt32(), 10);
            CHECK_EQ (copy[1].getFloat32(), 10.f);
            CHECK_EQ (copy[2].getString(), std::string ("Flap"));
            
            for (char n = 0; n < copy[3].getBlobSize(); n++)
                CHECK_EQ (copy[3].getBlob()[n], n);
            
            CHECK_EQ (copy[4].getInt64(), 55);
            CHECK_EQ (copy[5].getTimeTag().value, 0);
            CHECK_EQ (copy[6].getFloat64(), 2.0);
            CHECK_EQ (copy[7].getAlternateString(), std::string ("AlternateString"));
            CHECK_EQ (copy[8].getCharacter(), 'C');
            
            RgbaColour rgba (copy[9].getRgbaColour());
            CHECK_EQ (rgba.red, 64);
            CHECK_EQ (rgba.green, 65);
            CHECK_EQ (rgba.blue, 66);
            CHECK_EQ (rgba.alpha, 67);
            
            MidiMessageData midi (copy[10].getMidiMessage());
            CHECK_EQ (midi.portID, 1);
            CHECK_EQ (midi.status, 2);
            CHECK_EQ (midi.data1, 3);
            CHECK_EQ (midi.data2, 4);
            
            CHECK_EQ (copy[11].getBool(), true);
            CHECK_EQ (copy[12].getBool(), false);
            CHECK_EQ (copy[13].isNil(), true);
            CHECK_EQ (copy[14].isInfinitum(), true);
            CHECK_EQ (copy[15].isBeginArray(), true);
            CHECK_EQ (copy[16].isEndArray(), true);
        }
        // assign
        {
            OscMessage assign;
            assign = m;
            
            CHECK_EQ (assign.getAddressPattern(), std::string ("/t"));
            CHECK_EQ (assign[0].getInt32(), 10);
            CHECK_EQ (assign[1].getFloat32(), 10.f);
            CHECK_EQ (assign[2].getString(), std::string ("Flap"));
            
            for (char n = 0; n < assign[3].getBlobSize(); n++)
                CHECK_EQ (assign[3].getBlob()[n], n);
            
            CHECK_EQ (assign[4].getInt64(), 55);
            CHECK_EQ (assign[5].getTimeTag().value, 0);
            CHECK_EQ (assign[6].getFloat64(), 2.0);
            CHECK_EQ (assign[7].getAlternateString(), std::string ("AlternateString"));
            CHECK_EQ (assign[8].getCharacter(), 'C');
            
            RgbaColour rgba (assign[9].getRgbaColour());
            CHECK_EQ (rgba.red, 64);
            CHECK_EQ (rgba.green, 65);
            CHECK_EQ (rgba.blue, 66);
            CHECK_EQ (rgba.alpha, 67);
            
            MidiMessageData midi (assign[10].getMidiMessage());
            CHECK_EQ (midi.portID, 1);
            CHECK_EQ (midi.status, 2);
            CHECK_EQ (midi.data1, 3);
            CHECK_EQ (midi.data2, 4);
            
            CHECK_EQ (assign[11].getBool(), true);
            CHECK_EQ (assign[12].getBool(), false);
            CHECK_EQ (assign[13].isNil(), true);
            CHECK_EQ (assign[14].isInfinitum(), true);
            CHECK_EQ (assign[15].isBeginArray(), true);
            CHECK_EQ (assign[16].isEndArray(), true);
        }
    }

    TEST_CASE ("OscMessageCreationTest5")
    {
        {   //no argument test
            const char data[] = {'/','t','e','s','t','\0','\0','\0',',','\0','\0','\0'};
            OscMessage m = OscMessage::createFromEncodedData (data, sizeof (data));
            CHECK_EQ (sizeof (data), m.getEncodedSize());
            CHECK_EQ (m.isEmpty(), false);
            CHECK_EQ (m.getNumberOfArguments(), 0);
        }
        
        {   //bool argument test with 4 charlen typetag
            const char data[] = {'/','t','e','s','t','\0','\0','\0',',','T','F','\0'};
            OscMessage m = OscMessage::createFromEncodedData (data, sizeof (data));
            CHECK_EQ (sizeof (data), m.getEncodedSize());
            CHECK_EQ (m.isEmpty(), false);
            CHECK_EQ (m.getNumberOfArguments(), 2);
            CHECK_EQ (m.getArgument (0).isBool(), true);
            CHECK_EQ (m.getArgument (0).getBool(), true);
            CHECK_EQ (m.getArgument (1).isBool(), true);
            CHECK_EQ (m.getArgument (1).getBool(), false);
        }
        
        {   //single integer argument test
            const char data[] = {'/','t','e','s','t','\0','\0','\0',',','i','\0','\0',0,0,0,1};
            OscMessage m = OscMessage::createFromEncodedData (data, sizeof (data));
            CHECK_EQ (sizeof (data), m.getEncodedSize());
            CHECK_EQ (m.isEmpty(), false);
            CHECK_EQ (m.getNumberOfArguments(), 1);
            CHECK_EQ (m.getArgument(0).isInt32(), true);
            CHECK_EQ (m.getArgument(0).getInt32(), 1);
        }
        
        {   //single float argument test
            const char data[] = {'/','t','e','s','t','\0','\0','\0',',','f','\0','\0',63,-128,0,0};
            OscMessage m = OscMessage::createFromEncodedData (data, sizeof (data));
            CHECK_EQ (sizeof (data), m.getEncodedSize());
            CHECK_EQ (m.getArgument(0).isFloat32(), true);
            CHECK_EQ (m.getArgument(0).getFloat32(), 1.f);
        }
        
        {   //single bool argument test
            const char data[] = {'/','t','e','s','t','\0','\0','\0',',','T','\0','\0'};
            OscMessage m = OscMessage::createFromEncodedData (data, sizeof (data));
            CHECK_EQ (sizeof (data), m.getEncodedSize());
            CHECK_EQ (m.getArgument(0).isBool(), true);
            CHECK_EQ (m.getArgument(0).getBool(), true);
        }
        
        {   //single bool argument test
            const char data[] = {'/','t','e','s','t','\0','\0','\0',',','F','\0','\0'};
            OscMessage m = OscMessage::createFromEncodedData (data, sizeof (data));
            CHECK_EQ (sizeof (data), m.getEncodedSize());
            CHECK_EQ (m.getArgument(0).isBool(), true);
            CHECK_EQ (m.getArgument(0).getBool(), false);
        }
        
        {   //empty message test
            OscMessage m;
            CHECK_EQ (m.isEmpty(), true);
            CHECK_EQ (m.getAddressPattern(), "");
        }
        
        {   //address constructor test
            OscMessage m ("/new/address");
            CHECK_EQ (m.getAddressPattern(), "/new/address");
        }
        
        {   //set address function test
            OscMessage m;
            m.setAddressPattern("/new/address");
            CHECK_EQ (m.getAddressPattern(), "/new/address");
        }
        
        {// Test osc message (/test 1 2. hello 2. 1 bye) for multiple argument parsing // need to add blobs to this and bools
            const char data[] = {   '/','t','e','s','t','\0','\0','\0',',','i','f','s','f','i','s','\0',0,0,0,1,64,0,0,0,'h','e','l','l','o','\0','\0','\0',64,0,0,0,0,0,0,1,'b','y','e','\0'};
            //OscMessage mes1 (data, sizeof(data));
            OscMessage m2;
            
            m2.setAddressPattern ("/test");
            m2.addInt32 (1);
            m2.addFloat32 (2.f);
            m2.addString ("hello");
            m2.addFloat32 (2.f);
            m2.addInt32 (1);
            m2.addString ("bye");
            
            CHECK_EQ (sizeof (data), m2.getEncodedSize());
            CHECK_EQ (m2.getNumberOfArguments(), 6);
            CHECK_EQ (m2.getArgument (0).isInt32(), true);
            CHECK_EQ (m2.getArgument (0).getInt32(), 1);
            CHECK_EQ (m2.getArgument (1).isFloat32(), true);
            CHECK_EQ (m2.getArgument (1).getFloat32(), 2.f);
            CHECK_EQ (m2.getArgument (2).isString(), true);
            CHECK_EQ (m2.getArgument (2).getString(), "hello");
            CHECK_EQ (m2.getArgument (3).isFloat32(), true);
            CHECK_EQ (m2.getArgument (3).getFloat32(), 2.f);
            CHECK_EQ (m2.getArgument (4).isInt32(), true);
            CHECK_EQ (m2.getArgument (4).getInt32(), 1);
            CHECK_EQ (m2.getArgument (5).isString(), true);
            CHECK_EQ (m2.getArgument (5).getString(), "bye");
        }
    }

    TEST_CASE ("OscMessageEncodeTest1")
    {
        {
            // test of all 15 argument types
            // Address /t
            // 0  i = 10
            // 1  f = 10.f
            // 2  s = "Flap"
            // 3  b = 0,1,2,3,4
            // 4  h = 55
            // 5  t = 0
            // 6  d = 2.0
            // 7  S = "AlternateString"
            // 8  c = 'C'
            // 9  r = r = 64, g = 65, b = 66, a 67
            // 10 m = portID = 1, status = 2, data1 = 3, data2 = 4
            // 11 T = true
            // 12 F = false
            // 13 N = Nil
            // 14 I = inf
            // 15 [ = ]
            // 16 ] = [

            OscMessage m;
            m.setAddressPattern ("/t");
            m.addInt32 (10);
            m.addFloat32 (10.f);
            m.addString ("Flap");
            {
                char blob[] = {0x00,0x01,0x02,0x03,0x04};
                m.addBlob (blob, sizeof (blob));
            }
            m.addInt64 (55);
            {
                OscTimeTag  tt;
                tt.value = 0;
                m.addTimeTag (tt);
            }
            m.addFloat64 (2.0);
            m.addAlternateString ("AlternateString");
            m.addCharacter ('C');
            {
                RgbaColour rgba;
                rgba.red = 64;
                rgba.green = 65;
                rgba.blue = 66;
                rgba.alpha = 67;
                m.addRgbaColour (rgba);
            }
            {
                MidiMessageData midi;
                midi.portID = 1;
                midi.status = 2;
                midi.data1 = 3;
                midi.data2 = 4;
                m.addMidiMessage (midi);
            }
            m.addBool (true);
            m.addBool (false);
            m.addNil();
            m.addInfinitum();
            m.addBeginArray();
            m.addEndArray();
            
            CHECK_EQ (m.getAddressPattern(), std::string ("/t"));
            CHECK_EQ (m[0].getInt32(), 10);
            CHECK_EQ (m[1].getFloat32(), 10.f);
            CHECK_EQ (m[2].getString(), std::string ("Flap"));
            
            const size_t blobSize = m[3].getBlobSize();
            std::vector<char> blob (blobSize);
            m[3].getBlobData (blob.data());
            for (char n = 0; n < blobSize; n++)
                CHECK_EQ (blob[n], n);
            
            CHECK_EQ (m[4].getInt64(), 55);
            CHECK_EQ (m[5].getTimeTag().value, 0);
            CHECK_EQ (m[6].getFloat64(), 2.0);
            CHECK_EQ (m[7].getAlternateString(), std::string ("AlternateString"));
            CHECK_EQ (m[8].getCharacter(), 'C');
            
            RgbaColour rgba (m[9].getRgbaColour());
            CHECK_EQ (rgba.red, 64);
            CHECK_EQ (rgba.green, 65);
            CHECK_EQ (rgba.blue, 66);
            CHECK_EQ (rgba.alpha, 67);
            
            MidiMessageData midi (m[10].getMidiMessage());
            CHECK_EQ (midi.portID, 1);
            CHECK_EQ (midi.status, 2);
            CHECK_EQ (midi.data1, 3);
            CHECK_EQ (midi.data2, 4);
            
            CHECK_EQ (m[11].getBool(), true);
            CHECK_EQ (m[12].getBool(), false);
            CHECK_EQ (m[13].isNil(), true);
            CHECK_EQ (m[14].isInfinitum(), true);
            CHECK_EQ (m[15].isBeginArray(), true);
            CHECK_EQ (m[16].isEndArray(), true);
            
            //check argument string conversion:
            CHECK_EQ (m.getArgumentAsString (0), "10");
            CHECK_EQ (m.getArgumentAsString (1), "10.000000");
            CHECK_EQ (m.getArgumentAsString (2), "Flap");
            CHECK_EQ (m.getArgumentAsString (3), "blob[0x00,0x01,0x02,0x03,0x04]");
            CHECK_EQ (m.getArgumentAsString (4), "55");
            CHECK_EQ (m.getArgumentAsString (5), "0");
            CHECK_EQ (m.getArgumentAsString (6), "2.000000");
            CHECK_EQ (m.getArgumentAsString (7), "AlternateString");
            CHECK_EQ (m.getArgumentAsString (8), "'C'");
            CHECK_EQ (m.getArgumentAsString (9), "rgba[64,65,66,67]");
            CHECK_EQ (m.getArgumentAsString (10), "midi[portID=1,status=2,data1=3,data2=4]");
            CHECK_EQ (m.getArgumentAsString (11), "true");
            CHECK_EQ (m.getArgumentAsString (12), "false");
            CHECK_EQ (m.getArgumentAsString (13), "Nil");
            CHECK_EQ (m.getArgumentAsString (14), "inf");
            CHECK_EQ (m.getArgumentAsString (15), "[");
            CHECK_EQ (m.getArgumentAsString (16), "]");
            
            //now check encoding which should match this:
            char data[] = {0x2F,0x74,0x00,0x00,0x2C,0x69,0x66,0x73,0x62,0x68,0x74,0x64,0x53,0x63,0x72,0x6D,0x54,0x46,0x4E,0x49,0x5B,0x5D,0x00,0x00,0x00,0x00,0x00,0x0A,0x41,0x20,0x00,0x00,0x46,0x6C,0x61,0x70,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x05,0x00,0x01,0x02,0x03,0x04,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x37,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x40,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x41,0x6C,0x74,0x65,0x72,0x6E,0x61,0x74,0x65,0x53,0x74,0x72,0x69,0x6E,0x67,0x00,0x00,0x00,0x00,0x43,0x40,0x41,0x42,0x43,0x01,0x02,0x03,0x04};
            
            std::vector<char> encodedData (sizeof (data));
            const size_t bytesWritten = m.encode (encodedData.data(), encodedData.size());
            CHECK_EQ (sizeof (data), bytesWritten);
            CHECK_EQ (sizeof (data), encodedData.size());
            CHECK_EQ (sizeof (data), m.getEncodedSize());
            for (int i = 0; i < sizeof (data); i++)
                CHECK_EQ (data[i], encodedData[i]);
        }

    }

    TEST_CASE ("OscVariadicCreationTests")
    {
        {
            OscMessage m ("/hello", 2, 0.5f, "great string", 'v');
            
            CHECK_EQ (m.getNumberOfArguments(), 4);
            CHECK_EQ (m.getAddressPattern(), "/hello");
            CHECK (m[0].isInt32());
            CHECK (m[1].isFloat32());
            CHECK (m[2].isString());
            CHECK (m[3].isCharacter());
            CHECK_EQ (m[0].getInt32(), 2);
            CHECK_EQ (m[1].getFloat32(), 0.5f);
            CHECK_EQ (m[2].getString(), "great string");
            CHECK_EQ (m[3].getCharacter(), 'v');
        }
        
        {
            MidiMessageData midi;
            midi.portID = 1;
            midi.status = 2;
            midi.data1 = 3;
            midi.data2 = 4;
            
            OscMessage m ("/hello2", 0.3, false, midi);
            
            CHECK_EQ (m.getNumberOfArguments(), 3);
            CHECK_EQ (m.getAddressPattern(), "/hello2");
            CHECK (m[0].isFloat64());
            CHECK (m[1].isBool());
            CHECK (m[2].isMidiMessage());
            CHECK_EQ (m[0].getFloat64(), 0.3);
            CHECK_EQ (m[1].getBool(), false);
            CHECK_EQ (m[2].getMidiMessage().portID, midi.portID);
            CHECK_EQ (m[2].getMidiMessage().status, midi.status);
            CHECK_EQ (m[2].getMidiMessage().data1, midi.data1);
            CHECK_EQ (m[2].getMidiMessage().data2, midi.data2);
        }
        
        
        {
            int32_t i32 = 1123;
            float f = 0.43f;
            std::string s = "amazing";
            int64_t i64 = 2374182387162381;
            double d = 0.22;
            OscTimeTag tt;
            tt.value = 0;
            char c = 'x';
            RgbaColour rgba;
            rgba.red = 64;
            rgba.green = 65;
            rgba.blue = 66;
            rgba.alpha = 67;
            MidiMessageData midi;
            midi.portID = 1;
            midi.status = 2;
            midi.data1 = 3;
            midi.data2 = 4;
            bool b = true;
            
            OscMessage m ("/hello3", i32, f, s, i64, d, tt, c, rgba, midi, b);
            
            CHECK_EQ (m.getNumberOfArguments(), 10);
            CHECK_EQ (m.getAddressPattern(), "/hello3");
            CHECK (m[0].isInt32());
            CHECK_EQ (m[0].getInt32(), 1123);
            
            CHECK (m[1].isFloat32());
            CHECK_EQ (m[1].getFloat32(), 0.43f);
            
            CHECK (m[2].isString());
            CHECK_EQ (m[2].getString(), "amazing");
            
            CHECK (m[3].isInt64());
            CHECK_EQ (m[3].getInt64(), 2374182387162381);
            
            CHECK (m[4].isFloat64());
            CHECK_EQ (m[4].getFloat64(), 0.22);
            
            CHECK (m[5].isTimeTag());
            CHECK_EQ (m[5].getTimeTag().value, 0);
            
            CHECK (m[6].isCharacter());
            CHECK_EQ (m[6].getCharacter(), 'x');
            
            CHECK (m[7].isRgbaColour());
            CHECK_EQ (m[7].getRgbaColour().red, 64);
            CHECK_EQ (m[7].getRgbaColour().green, 65);
            CHECK_EQ (m[7].getRgbaColour().blue, 66);
            CHECK_EQ (m[7].getRgbaColour().alpha, 67);
            
            CHECK (m[8].isMidiMessage());
            CHECK_EQ (m[8].getMidiMessage().portID, midi.portID);
            CHECK_EQ (m[8].getMidiMessage().status, midi.status);
            CHECK_EQ (m[8].getMidiMessage().data1, midi.data1);
            CHECK_EQ (m[8].getMidiMessage().data2, midi.data2);
            
            CHECK (m[9].isBool());
            CHECK_EQ (m[9].getBool(), true);
        }
    }

    TEST_CASE ("OscMessageIteratorTest")
    {
        // test of all 15 argument types
        // Address /t
        // 0  i = 10
        // 1  f = 10.f
        // 2  s = "Flap"
        // 3  b = 0,1,2,3,4
        // 4  h = 55
        // 5  t = 0
        // 6  d = 2.0
        // 7  S = "AlternateString"
        // 8  c = 'C'
        // 9  r = r = 64, g = 65, b = 66, a 67
        // 10 m = portID = 1, status = 2, data1 = 3, data2 = 4
        // 11 T = true
        // 12 F = false
        // 13 N = Nil
        // 14 I = inf
        // 15 [ = ]
        // 16 ] = [
        char data[] = {0x2F,0x74,0x00,0x00,0x2C,0x69,0x66,0x73,0x62,0x68,0x74,0x64,0x53,0x63,0x72,0x6D,0x54,0x46,0x4E,0x49,0x5B,0x5D,0x00,0x00,0x00,0x00,0x00,0x0A,0x41,0x20,0x00,0x00,0x46,0x6C,0x61,0x70,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x05,0x00,0x01,0x02,0x03,0x04,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x37,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x40,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x41,0x6C,0x74,0x65,0x72,0x6E,0x61,0x74,0x65,0x53,0x74,0x72,0x69,0x6E,0x67,0x00,0x00,0x00,0x00,0x43,0x40,0x41,0x42,0x43,0x01,0x02,0x03,0x04};
        OscMessage m = OscMessage::createFromEncodedData (data, sizeof (data));
        
        int argumentCounter = 0;
        for (const auto& a : m)
        {
            a.isBool(); //suppress warning
            argumentCounter++;
        }
        
        CHECK (argumentCounter == 17);
    }

    TEST_CASE ("OscMessageEqualityTests")
    {
        OscMessage m1 ("/address", 1, 2.f, 3.0, "four");
        OscMessage m2 ("/address", 1, 2.f, 3.0, "four");
        OscMessage m3 ("/addrest", 1, 2.f, 3.0, "four");
        OscMessage m4 ("/address", 2, 2.f, 3.0, "four");
        OscMessage m5 ("/address", 1, 3.f, 3.0, "four");
        OscMessage m6 ("/address", 1, 2.f, 4.0, "four");
        OscMessage m7 ("/address", 1, 2.f, 3.0, "five");
        
        CHECK_EQ (m1 == m2, true);
        CHECK_EQ (m1 == m3, false);
        CHECK_EQ (m1 == m4, false);
        CHECK_EQ (m1 == m5, false);
        CHECK_EQ (m1 == m6, false);
        CHECK_EQ (m1 == m7, false);
        
        CHECK_EQ (m1 != m2, false);
        CHECK_EQ (m1 != m3, true);
        CHECK_EQ (m1 != m4, true);
        CHECK_EQ (m1 != m5, true);
        CHECK_EQ (m1 != m6, true);
        CHECK_EQ (m1 != m7, true);
    }
}
