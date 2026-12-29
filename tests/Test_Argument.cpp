#include "doctest.h"
#include "TestHelpers.h"

#include <algorithm>

//=============================================================
TEST_SUITE ("Int32Tests")
{
    TEST_CASE ("OscArgumentInt32Tests1")
    {
        osc::Argument argument;
        argument.setInt32 (57382);
        CHECK_EQ (argument.getInt32(), 57382);
        CHECK_EQ (argument.getType(), osc::TypeTag::Int32);
        CHECK_EQ (argument.getEncodedSize(), 4);
            
        char bytes[4];
        argument.encode (bytes, sizeof(bytes));
        CHECK_EQ (bytes[0], static_cast<char> (0x00));
        CHECK_EQ (bytes[1], static_cast<char> (0x00));
        CHECK_EQ (bytes[2], static_cast<char> (0xE0));
        CHECK_EQ (bytes[3], static_cast<char> (0x26));
    }

    TEST_CASE ("OscArgumentInt32Tests2")
    {
        osc::Argument argument;
        argument.setInt32 (-4382);
        CHECK_EQ (argument.getInt32(), -4382);
        CHECK_EQ (argument.getType(), osc::TypeTag::Int32);
        CHECK_EQ (argument.getEncodedSize(), 4);
        
        char bytes[4];
        argument.encode (bytes, sizeof (bytes));

        CHECK_EQ (bytes[0], static_cast<char> (0xFF));
        CHECK_EQ (bytes[1], static_cast<char> (0xFF));
        CHECK_EQ (bytes[2], static_cast<char> (0xEE));
        CHECK_EQ (bytes[3], static_cast<char> (0xE2));
    }

    TEST_CASE ("OscArgumentInt32Tests3")
    {
        osc::Argument argument;
        argument.setInt32 (0);
        CHECK_EQ (argument.getInt32(), 0);
        CHECK_EQ (argument.getType(), osc::TypeTag::Int32);
        CHECK_EQ (argument.getEncodedSize(), 4);
        
        char bytes[4];
        argument.encode (bytes, sizeof (bytes));
        
        CHECK_EQ (bytes[0], static_cast<char> (0x00));
        CHECK_EQ (bytes[1], static_cast<char> (0x00));
        CHECK_EQ (bytes[2], static_cast<char> (0x00));
        CHECK_EQ (bytes[3], static_cast<char> (0x00));
    }

    TEST_CASE ("OscArgumentInt32Tests4")
    {
        for (int i = -1000; i < 1000; i++)
        {
            // create an argument
            osc::Argument argument1;
            argument1.setInt32 (i);
            CHECK_EQ (argument1.getInt32(), i);
            CHECK_EQ (argument1.getType(), osc::TypeTag::Int32);
            CHECK_EQ (argument1.getEncodedSize(), 4);
        }
    }
}

//=============================================================
TEST_SUITE ("Float32Tests")
{
    TEST_CASE ("OscArgumentFloat32Tests1")
    {
        osc::Argument argument;
        argument.setFloat32 (482.364f);
        CHECK_EQ (argument.getFloat32(), 482.364f);
        CHECK_EQ (argument.getType(), osc::TypeTag::Float32);
        CHECK_EQ (argument.getEncodedSize(), 4);
        
        char bytes[4];
        argument.encode (bytes, sizeof (bytes));
        CHECK_EQ (bytes[0], static_cast<char> (0x43));
        CHECK_EQ (bytes[1], static_cast<char> (0xF1));
        CHECK_EQ (bytes[2], static_cast<char> (0x2E));
        CHECK_EQ (bytes[3], static_cast<char> (0x98));
    }

    TEST_CASE ("OscArgumentFloat32Tests2")
    {
        osc::Argument argument;
        argument.setFloat32 (-1825.2365f);
        CHECK_EQ (argument.getFloat32(), -1825.2365f);
        CHECK_EQ (argument.getType(), osc::TypeTag::Float32);
        CHECK_EQ (argument.getEncodedSize(), 4);
        
        char bytes[4];
        argument.encode (bytes, sizeof (bytes));
        CHECK_EQ (bytes[0], static_cast<char> (0xC4));
        CHECK_EQ (bytes[1], static_cast<char> (0xE4));
        CHECK_EQ (bytes[2], static_cast<char> (0x27));
        CHECK_EQ (bytes[3], static_cast<char> (0x91));
    }

    TEST_CASE ("OscArgumentFloat32Tests3")
    {
        osc::Argument argument;
        argument.setFloat32 (0.f);
        CHECK_EQ (argument.getFloat32(), 0.f);
        CHECK_EQ (argument.getType(), osc::TypeTag::Float32);
        CHECK_EQ (argument.getEncodedSize(), 4);
        
        char bytes[4];
        argument.encode (bytes, sizeof (bytes));
        CHECK_EQ (bytes[0], static_cast<char> (0x00));
        CHECK_EQ (bytes[1], static_cast<char> (0x00));
        CHECK_EQ (bytes[2], static_cast<char> (0x00));
        CHECK_EQ (bytes[3], static_cast<char> (0x00));
    }

    TEST_CASE ("OscArgumentFloat32Tests4")
    {
        for (float f = -1000; f < 1000; f++)
        {
            // create an argument
            osc::Argument argument1;
            argument1.setFloat32 (f);
            CHECK_EQ (argument1.getFloat32(), f);
            CHECK_EQ (argument1.getType(), osc::TypeTag::Float32);
            CHECK_EQ (argument1.getEncodedSize(), 4);
        }
    }
}

//=============================================================
TEST_SUITE ("Int64Tests")
{
    TEST_CASE ("OscArgumentInt64Tests1")
    {
        osc::Argument argument;
        argument.setInt64 (1004294967295);
        CHECK_EQ (argument.getInt64(), 1004294967295);
        CHECK_EQ (argument.getType(), osc::TypeTag::Int64);
        CHECK_EQ (argument.getEncodedSize(), 8);
        
        char bytes[8];
        argument.encode (bytes, sizeof (bytes));
        CHECK_EQ (bytes[0], static_cast<char> (0x00));
        CHECK_EQ (bytes[1], static_cast<char> (0x00));
        CHECK_EQ (bytes[2], static_cast<char> (0x00));
        CHECK_EQ (bytes[3], static_cast<char> (0xE9));
        CHECK_EQ (bytes[4], static_cast<char> (0xD4));
        CHECK_EQ (bytes[5], static_cast<char> (0xA5));
        CHECK_EQ (bytes[6], static_cast<char> (0x0F));
        CHECK_EQ (bytes[7], static_cast<char> (0xFF));
    }

    TEST_CASE ("OscArgumentInt64Tests2")
    {
        osc::Argument argument;
        argument.setInt64 (9223372036854775807);
        CHECK_EQ (argument.getInt64(), 9223372036854775807);
        CHECK_EQ (argument.getType(), osc::TypeTag::Int64);
        CHECK_EQ (argument.getEncodedSize(), 8);
        
        char bytes[8];
        argument.encode (bytes, sizeof (bytes));
        CHECK_EQ (bytes[0], static_cast<char> (0x7F));
        CHECK_EQ (bytes[1], static_cast<char> (0xFF));
        CHECK_EQ (bytes[2], static_cast<char> (0xFF));
        CHECK_EQ (bytes[3], static_cast<char> (0xFF));
        CHECK_EQ (bytes[4], static_cast<char> (0xFF));
        CHECK_EQ (bytes[5], static_cast<char> (0xFF));
        CHECK_EQ (bytes[6], static_cast<char> (0xFF));
        CHECK_EQ (bytes[7], static_cast<char> (0xFF));
    }

    TEST_CASE ("OscArgumentInt64Tests3")
    {
        osc::Argument argument;
        argument.setInt64 (0);
        CHECK_EQ (argument.getInt64(), 0);
        CHECK_EQ (argument.getType(), osc::TypeTag::Int64);
        CHECK_EQ (argument.getEncodedSize(), 8);
        
        char bytes[8];
        argument.encode (bytes, sizeof (bytes));
        CHECK_EQ (bytes[0], static_cast<char> (0x00));
        CHECK_EQ (bytes[1], static_cast<char> (0x00));
        CHECK_EQ (bytes[2], static_cast<char> (0x00));
        CHECK_EQ (bytes[3], static_cast<char> (0x00));
        CHECK_EQ (bytes[4], static_cast<char> (0x00));
        CHECK_EQ (bytes[5], static_cast<char> (0x00));
        CHECK_EQ (bytes[6], static_cast<char> (0x00));
        CHECK_EQ (bytes[7], static_cast<char> (0x00));
    }

    TEST_CASE ("OscArgumentInt64Tests4")
    {
        for (int64_t i = 1000000000000; i < 1000000001000; i++)
        {
            // create an argument
            osc::Argument argument1;
            argument1.setInt64 (i);
            CHECK_EQ (argument1.getInt64(), i);
            CHECK_EQ (argument1.getType(), osc::TypeTag::Int64);
            CHECK_EQ (argument1.getEncodedSize(), 8);
        }
    }
}

//=============================================================
TEST_SUITE ("Float64Tests")
{
    TEST_CASE ("OscArgumentFloat64Tests1")
    {
        osc::Argument argument;
        argument.setFloat64 (12323274882.232123214);
        CHECK_EQ (argument.getFloat64(), 12323274882.232123214);
        CHECK_EQ (argument.getType(), osc::TypeTag::Float64);
        CHECK_EQ (argument.getEncodedSize(), 8);
        
        char bytes[8];
        argument.encode (bytes, sizeof (bytes));
        CHECK_EQ (bytes[0], static_cast<char> (0x42));
        CHECK_EQ (bytes[1], static_cast<char> (0x06));
        CHECK_EQ (bytes[2], static_cast<char> (0xF4));
        CHECK_EQ (bytes[3], static_cast<char> (0x32));
        CHECK_EQ (bytes[4], static_cast<char> (0x04));
        CHECK_EQ (bytes[5], static_cast<char> (0x11));
        CHECK_EQ (bytes[6], static_cast<char> (0xDB));
        CHECK_EQ (bytes[7], static_cast<char> (0x63));
    }

    TEST_CASE ("OscArgumentFloat64Tests2")
    {
        osc::Argument argument;
        argument.setFloat64 (-2748582345.2334722);
        CHECK_EQ (argument.getFloat64(), -2748582345.2334722);
        CHECK_EQ (argument.getType(), osc::TypeTag::Float64);
        CHECK_EQ (argument.getEncodedSize(), 8);
        
        char bytes[8];
        argument.encode (bytes, sizeof (bytes));
        CHECK_EQ (bytes[0], static_cast<char> (0xC1));
        CHECK_EQ (bytes[1], static_cast<char> (0xE4));
        CHECK_EQ (bytes[2], static_cast<char> (0x7A));
        CHECK_EQ (bytes[3], static_cast<char> (0x81));
        CHECK_EQ (bytes[4], static_cast<char> (0x39));
        CHECK_EQ (bytes[5], static_cast<char> (0x27));
        CHECK_EQ (bytes[6], static_cast<char> (0x78));
        CHECK_EQ (bytes[7], static_cast<char> (0x9B));
    }

    TEST_CASE ("OscArgumentFloat64Tests3")
    {
        osc::Argument argument;
        argument.setFloat64 (0.);
        CHECK_EQ (argument.getFloat64(), 0.);
        CHECK_EQ (argument.getType(), osc::TypeTag::Float64);
        CHECK_EQ (argument.getEncodedSize(), 8);
        
        char bytes[8];
        argument.encode (bytes, sizeof (bytes));
        CHECK_EQ (bytes[0], static_cast<char> (0x00));
        CHECK_EQ (bytes[1], static_cast<char> (0x00));
        CHECK_EQ (bytes[2], static_cast<char> (0x00));
        CHECK_EQ (bytes[3], static_cast<char> (0x00));
        CHECK_EQ (bytes[4], static_cast<char> (0x00));
        CHECK_EQ (bytes[5], static_cast<char> (0x00));
        CHECK_EQ (bytes[6], static_cast<char> (0x00));
        CHECK_EQ (bytes[7], static_cast<char> (0x00));
    }

    TEST_CASE ("OscArgumentFloat64Tests4")
    {
        for (double d = 10000000; d < 10001000; d += 1.2)
        {
            // create an argument
            osc::Argument argument1;
            argument1.setFloat64 (d);
            CHECK_EQ (argument1.getFloat64(), d);
            CHECK_EQ (argument1.getType(), osc::TypeTag::Float64);
            CHECK_EQ (argument1.getEncodedSize(), 8);
        }
    }
}

//=============================================================
TEST_SUITE ("TimeTagTests")
{
    TEST_CASE ("OscArgumentTimeTagTests1")
    {
        osc::TimeTag oscTimeTag;
        oscTimeTag.value = static_cast<uint64_t> (73278123512);
        
        osc::Argument argument;
        argument.setTimeTag (oscTimeTag);
        CHECK_EQ (argument.getTimeTag().value, oscTimeTag.value);
        CHECK_EQ (argument.getType(), osc::TypeTag::TimeTag);
        CHECK_EQ (argument.getEncodedSize(), 8);
        
        char bytes[8];
        argument.encode (bytes, sizeof (bytes));
        CHECK_EQ (bytes[0], static_cast<char> (0x00));
        CHECK_EQ (bytes[1], static_cast<char> (0x00));
        CHECK_EQ (bytes[2], static_cast<char> (0x00));
        CHECK_EQ (bytes[3], static_cast<char> (0x11));
        CHECK_EQ (bytes[4], static_cast<char> (0x0F));
        CHECK_EQ (bytes[5], static_cast<char> (0xB7));
        CHECK_EQ (bytes[6], static_cast<char> (0x6D));
        CHECK_EQ (bytes[7], static_cast<char> (0xF8));
    }

    TEST_CASE ("OscArgumentTimeTagTests2")
    {
        for (uint64_t v = 10000000; v < 10001000; v ++)
        {
            osc::TimeTag oscTimeTag;
            oscTimeTag.value = static_cast<uint64_t> (v);
            
            // create an argument
            osc::Argument argument1;
            argument1.setTimeTag (oscTimeTag);
            CHECK_EQ (argument1.getTimeTag().value, oscTimeTag.value);
            CHECK_EQ (argument1.getType(), osc::TypeTag::TimeTag);
            CHECK_EQ (argument1.getEncodedSize(), 8);
        }
    }
}

//=============================================================
TEST_SUITE ("CharacterTests")
{
    TEST_CASE ("OscArgumentCharacterTests1")
    {
        osc::Argument argument;
        argument.setCharacter ('x');
        CHECK_EQ (argument.getCharacter(), 'x');
        CHECK_EQ (argument.getType(), osc::TypeTag::Character);
        CHECK_EQ (argument.getEncodedSize(), 4);
        
        char bytes[4];
        argument.encode (bytes, sizeof (bytes));
        CHECK_EQ (bytes[0], static_cast<char> (0x00));
        CHECK_EQ (bytes[1], static_cast<char> (0x00));
        CHECK_EQ (bytes[2], static_cast<char> (0x00));
        CHECK_EQ (bytes[3], static_cast<char> (0x78));
    }

    TEST_CASE ("OscArgumentCharacterTests2")
    {
        for (int i = 0; i < 255; i++)
        {
            char c = static_cast<char> (i);
            // create an argument
            osc::Argument argument1;
            argument1.setCharacter (c);
            CHECK_EQ (argument1.getCharacter(), c);
            CHECK_EQ (argument1.getType(), osc::TypeTag::Character);
            CHECK_EQ (argument1.getEncodedSize(), 4);
        }
    }
}

//=============================================================
TEST_SUITE ("RgbaColourTests")
{
    TEST_CASE ("OscArgumentRgbaTests1")
    {
        osc::Argument argument;
        osc::RgbaColour colour;
        colour.red = static_cast<char> (255);
        colour.green = static_cast<char> (0);
        colour.blue = static_cast<char> (122);
        colour.alpha = static_cast<char> (255);
        argument.setRgbaColour (colour);
        CHECK_EQ (argument.getRgbaColour().red, 255);
        CHECK_EQ (argument.getRgbaColour().green, 0);
        CHECK_EQ (argument.getRgbaColour().blue, 122);
        CHECK_EQ (argument.getRgbaColour().alpha, 255);
        CHECK_EQ (argument.getType(), osc::TypeTag::RgbaColour);
        CHECK_EQ (argument.getEncodedSize(), 4);
        
        unsigned char bytes[4];
        argument.encode ((char*)bytes, sizeof (bytes));
        CHECK_EQ (bytes[0], 0xFF);
        CHECK_EQ (bytes[1], 0x00);
        CHECK_EQ (bytes[2], 0x7A);
        CHECK_EQ (bytes[3], 0xFF);
    }

    TEST_CASE ("OscArgumentRgbaTests2")
    {
        for (int i = 0; i < 1000; i++)
        {
            osc::Argument argument1;
            osc::RgbaColour colour (rand() % 255, rand() % 255, rand() % 255, rand() % 255);
            argument1.setRgbaColour (colour);
            CHECK_EQ (argument1.getRgbaColour().red, colour.red);
            CHECK_EQ (argument1.getRgbaColour().green, colour.green);
            CHECK_EQ (argument1.getRgbaColour().blue, colour.blue);
            CHECK_EQ (argument1.getRgbaColour().alpha, colour.alpha);
            CHECK_EQ (argument1.getType(), osc::TypeTag::RgbaColour);
            CHECK_EQ (argument1.getEncodedSize(), 4);
        }
    }
}

//=============================================================
TEST_SUITE ("MidiMessageTests")
{
    TEST_CASE ("OscArgumentMidiMessageTests1")
    {
        osc::Argument argument;
        osc::MidiMessage m = { 0x00, 0x00, 0x00, 0x00 };
        argument.setMidiMessage (m);
        CHECK_EQ (argument.getMidiMessage().portID, m.portID);
        CHECK_EQ (argument.getMidiMessage().status, m.status);
        CHECK_EQ (argument.getMidiMessage().data1, m.data1);
        CHECK_EQ (argument.getMidiMessage().data2, m.data2);
        CHECK_EQ (argument.getType(), osc::TypeTag::MidiMessage);
        CHECK_EQ (argument.getEncodedSize(), 4);
        
        char bytes[4];
        argument.encode (bytes, sizeof (bytes));
        CHECK_EQ (bytes[0], 0x00);
        CHECK_EQ (bytes[1], 0x00);
        CHECK_EQ (bytes[2], 0x00);
        CHECK_EQ (bytes[3], 0x00);
    }

    TEST_CASE ("OscArgumentCharacterTests2")
    {
        osc::Argument argument;
        osc::MidiMessage m = { 0x56, 0x78, 0x7C, 0x02 };
        argument.setMidiMessage (m);
        CHECK_EQ (argument.getMidiMessage().portID, m.portID);
        CHECK_EQ (argument.getMidiMessage().status, m.status);
        CHECK_EQ (argument.getMidiMessage().data1, m.data1);
        CHECK_EQ (argument.getMidiMessage().data2, m.data2);
        CHECK_EQ (argument.getType(), osc::TypeTag::MidiMessage);
        CHECK_EQ (argument.getEncodedSize(), 4);
        
        char bytes[4];
        argument.encode (bytes, sizeof (bytes));
        CHECK_EQ ((unsigned char)bytes[3], 0x02);
        CHECK_EQ ((unsigned char)bytes[2], 0x7C);
        CHECK_EQ ((unsigned char)bytes[1], 0x78);
        CHECK_EQ ((unsigned char)bytes[0], 0x56);
    }

    TEST_CASE ("OscArgumentMidiMessageTests3")
    {
        for (int i = 0; i < 1000; i++)
        {
            osc::Argument argument1;
            osc::MidiMessage m (rand() % 255, rand() % 255, rand() % 255, rand() % 255);

            argument1.setMidiMessage (m);
            CHECK_EQ (argument1.getMidiMessage().portID, m.portID);
            CHECK_EQ (argument1.getMidiMessage().status, m.status);
            CHECK_EQ (argument1.getMidiMessage().data1, m.data1);
            CHECK_EQ (argument1.getMidiMessage().data2, m.data2);
            CHECK_EQ (argument1.getType(), osc::TypeTag::MidiMessage);
            CHECK_EQ (argument1.getEncodedSize(), 4);
        }
    }
}

//=============================================================
TEST_SUITE ("StringTests")
{
    TEST_CASE ("OscArgumentStringTests1")
    {
        osc::Argument argument;
        argument.setString ("OSC");
        CHECK_EQ (argument.getType(), osc::TypeTag::String);
        CHECK_EQ (argument.getEncodedSize(), 4);
        CHECK_EQ (argument.getString(), "OSC");
        
        char bytes[4];
        argument.encode (bytes, sizeof (bytes));
        CHECK_EQ (bytes[0], 'O');
        CHECK_EQ (bytes[1], 'S');
        CHECK_EQ (bytes[2], 'C');
        CHECK_EQ (bytes[3], '\0');
    }

    TEST_CASE ("OscArgumentStringTests2")
    {
        osc::Argument argument;
        argument.setString ("data");
        CHECK_EQ (argument.getType(), osc::TypeTag::String);
        CHECK_EQ (argument.getEncodedSize(), 8);
        CHECK_EQ (argument.getString(), "data");
        
        char bytes[8];
        argument.encode (bytes, sizeof (bytes));
        CHECK_EQ (bytes[0], 'd');
        CHECK_EQ (bytes[1], 'a');
        CHECK_EQ (bytes[2], 't');
        CHECK_EQ (bytes[3], 'a');
        CHECK_EQ (bytes[4], '\0');
        CHECK_EQ (bytes[5], '\0');
        CHECK_EQ (bytes[6], '\0');
        CHECK_EQ (bytes[7], '\0');
    }

    TEST_CASE ("OscArgumentStringTests3")
    {
        osc::Argument argument;
        argument.setAlternateString ("alt");
        CHECK_EQ (argument.getType(), osc::TypeTag::AlternateString);
        CHECK_EQ (argument.getEncodedSize(), 4);
        CHECK_EQ (argument.getAlternateString(), "alt");
        
        char bytes[4];
        argument.encode (bytes, sizeof (bytes));
        CHECK_EQ (bytes[0], 'a');
        CHECK_EQ (bytes[1], 'l');
        CHECK_EQ (bytes[2], 't');
        CHECK_EQ (bytes[3], '\0');
    }

    TEST_CASE ("OscArgumentStringTests4")
    {
        for (int i = 0; i < 1000; i++)
        {
            std::string s;
            
            // make a random string
            for (int n = 0; n < 3 + (rand() % 20); n++)
                s += static_cast<char> (65 + (rand () % (122 - 65)));
            
            size_t sizeInBytes = s.length() + 1;
            
            if (sizeInBytes % 4 != 0)
                sizeInBytes = sizeInBytes + (4 - (sizeInBytes % 4));
            
            osc::Argument argument1;
            argument1.setString (s);
            CHECK_EQ (argument1.getType(), osc::TypeTag::String);
            CHECK_EQ (argument1.getEncodedSize(), sizeInBytes);
            CHECK_EQ (argument1.getString(), s);
        }
    }
}

//=============================================================
TEST_SUITE ("BlobTests")
{
    TEST_CASE ("OscArgumentBlobTests1")
    {
        // test blob with size multiple of 8
        const char text1[] = {'H','i',' ','S','e','b','!','!'};
        osc::Argument argument1;
        argument1.setBlob (text1, sizeof (text1));
        CHECK_EQ (argument1.getType(), osc::TypeTag::Blob);
        CHECK_EQ (argument1.getEncodedSize(), 12);
        CHECK_EQ (argument1.getBlob().size(), 8);
        
        char blobDataRetrieved[8];
        std::copy (argument1.getBlob().begin(), argument1.getBlob().end(), blobDataRetrieved);
        
        for (int i = 0; i < 8; i++)
            CHECK_EQ (blobDataRetrieved[i], text1[i]);
    }

    TEST_CASE ("OscArgumentBlobTests2")
    {
        // test for blob with padding
        const char text2[] = {'H','i',' ','S','e','b','!','!', '!'};
        osc::Argument argument;
        argument.setBlob (text2, sizeof (text2));
        CHECK_EQ (argument.getType(), osc::TypeTag::Blob);
        CHECK_EQ (argument.getEncodedSize(), 16);
        CHECK_EQ (argument.getBlob().size(), 9);
        
        char bytes[16];
        argument.encode (bytes, sizeof (bytes));
        
        CHECK_EQ (bytes[4], 'H');
        CHECK_EQ (bytes[5], 'i');
        CHECK_EQ (bytes[6], ' ');
        CHECK_EQ (bytes[7], 'S');
        CHECK_EQ (bytes[8], 'e');
        CHECK_EQ (bytes[9], 'b');
        CHECK_EQ (bytes[10], '!');
        CHECK_EQ (bytes[11], '!');
        CHECK_EQ (bytes[12], '!');
        CHECK_EQ (bytes[13], 0);
        CHECK_EQ (bytes[14], 0);
        CHECK_EQ (bytes[15], 0);
        
        char blobDataRetrieved[9];
        std::copy (argument.getBlob().begin(), argument.getBlob().end(), blobDataRetrieved);
        
        for (int i = 0; i < 9; i++)
            CHECK_EQ (blobDataRetrieved[i], text2[i]);
    }
}

//=============================================================
TEST_SUITE ("OtherTypes")
{
    TEST_CASE ("OscArgumentBoolTests")
    {
        osc::Argument argument1;
        argument1.setBool (true);
        CHECK_EQ (argument1.getBool(), true);
        CHECK_EQ (argument1.getType(), osc::TypeTag::BoolTrue);
        CHECK_EQ (argument1.getEncodedSize(), 0);
        
        osc::Argument argument2;
        argument2.setBool (false);
        CHECK_EQ (argument2.getBool(), false);
        CHECK_EQ (argument2.getType(), osc::TypeTag::BoolFalse);
        CHECK_EQ (argument2.getEncodedSize(), 0);
    }

    TEST_CASE ("OscArgumentNilTests")
    {
        osc::Argument argument;
        argument.setNil();
        CHECK_EQ (argument.getType(), osc::TypeTag::Null);
        CHECK_EQ (argument.getEncodedSize(), 0);
    }

    TEST_CASE ("OscArgumentInfinitumTests")
    {
        osc::Argument argument;
        argument.setInfinitum();
        CHECK_EQ (argument.getType(), osc::TypeTag::Infinitum);
        CHECK_EQ (argument.getEncodedSize(), 0);
    }

    TEST_CASE ("OscArgumentBeginArrayTests")
    {
        osc::Argument argument;
        argument.setBeginArray();
        CHECK_EQ (argument.getType(), osc::TypeTag::BeginArray);
        CHECK_EQ (argument.getEncodedSize(), 0);
    }

    TEST_CASE ("OscArgumentEndArrayTests")
    {
        osc::Argument argument;
        argument.setEndArray();
        CHECK_EQ (argument.getType(), osc::TypeTag::EndArray);
        CHECK_EQ (argument.getEncodedSize(), 0);
    }

    TEST_CASE ("OscArgumentCopyMoveAssign")
    {
        {
            int value = -42;
            osc::Argument arg (value);
            
            osc::Argument copy = arg;
            CHECK_EQ (copy.getType(), osc::TypeTag::Int32);
            CHECK_EQ (copy.getInt32(), value);
            
            osc::Argument assignment ("this will be overwritten!");
            assignment = copy;
            CHECK_EQ (assignment.getType(), osc::TypeTag::Int32);
            CHECK_EQ (assignment.getInt32(), value);
        }
        {
            const size_t numBytes = 412;
            std::vector<char> blob (numBytes);
            for (auto& c : blob)
                c = rand();

            osc::Argument arg (blob.data(), numBytes);
            for (int i = 0; i < numBytes; i++)
                CHECK_EQ (blob[i], arg.getBlob()[i]);

            osc::Argument copy (arg);
            CHECK_EQ (copy.getType(), osc::TypeTag::Blob);
            for (int i = 0; i < numBytes; i++)
                CHECK_EQ (copy.getBlob()[i], blob[i]);
            
            osc::Argument assignment ("this will be overwritten!");
            assignment = copy;
            CHECK_EQ (assignment.getType(), osc::TypeTag::Blob);
            for (int i = 0; i < numBytes; i++)
                CHECK_EQ (assignment.getBlob()[i], blob[i]);
        }
    }

    TEST_CASE ("OscArgumentEqualityTests")
    {
        osc::Argument a1;
        osc::Argument a2;
        
        a1.setInt32 (1);
        a2.setInt32 (1);
        CHECK_EQ (a1 == a2, true);
        CHECK_EQ (a1 != a2, false);
        a2.setInt32 (2);
        CHECK_EQ (a1 == a2, false);
        CHECK_EQ (a1 != a2, true);
        
        a1.setFloat32 (1.f);
        a2.setFloat32 (1.f);
        CHECK_EQ (a1 == a2, true);
        CHECK_EQ (a1 != a2, false);
        a2.setFloat32 (2.f);
        CHECK_EQ (a1 == a2, false);
        CHECK_EQ (a1 != a2, true);
        
        a1.setString ("string");
        a2.setString ("string");
        CHECK_EQ (a1 == a2, true);
        CHECK_EQ (a1 != a2, false);
        a2.setString ("strinf");
        CHECK_EQ (a1 == a2, false);
        CHECK_EQ (a1 != a2, true);
        
        char blob[] = "blob";
        a1.setBlob (blob, sizeof (blob));
        a2.setBlob (blob, sizeof (blob));
        CHECK_EQ (a1 == a2, true);
        CHECK_EQ (a1 != a2, false);
        blob[0] = 'c';
        a2.setBlob (blob, sizeof (blob));
        CHECK_EQ (a1 == a2, false);
        CHECK_EQ (a1 != a2, true);
        
        a1.setInt64 (64);
        a2.setInt64 (64);
        CHECK_EQ (a1 == a2, true);
        CHECK_EQ (a1 != a2, false);
        a2.setInt64 (65);
        CHECK_EQ (a1 == a2, false);
        CHECK_EQ (a1 != a2, true);
        
        a1.setFloat64 (64.0);
        a2.setFloat64 (64.0);
        CHECK_EQ (a1 == a2, true);
        CHECK_EQ (a1 != a2, false);
        a2.setFloat64 (65.0);
        CHECK_EQ (a1 == a2, false);
        CHECK_EQ (a1 != a2, true);
        
        a1.setTimeTag ({10,10});
        a2.setTimeTag ({10,10});
        CHECK_EQ (a1 == a2, true);
        a2.setTimeTag ({10,11});
        CHECK_EQ (a1 == a2, false);

        a1.setAlternateString ("AlternateString");
        a2.setAlternateString ("AlternateString");
        CHECK_EQ (a1 == a2, true);
        CHECK_EQ (a1 != a2, false);
        a2.setAlternateString ("AlternateStrinf");
        CHECK_EQ (a1 == a2, false);
        CHECK_EQ (a1 != a2, true);

        a1.setCharacter ('c');
        a2.setCharacter ('c');
        CHECK_EQ (a1 == a2, true);
        CHECK_EQ (a1 != a2, false);
        a2.setCharacter ('d');
        CHECK_EQ (a1 == a2, false);
        CHECK_EQ (a1 != a2, true);

        a1.setRgbaColour ({64, 64, 64, 64});
        a2.setRgbaColour ({64, 64, 64, 64});
        CHECK_EQ (a1 == a2, true);
        CHECK_EQ (a1 != a2, false);
        a2.setRgbaColour ({65, 64, 64, 64});
        CHECK_EQ (a1 == a2, false);
        CHECK_EQ (a1 != a2, true);
        
        a1.setMidiMessage ({10, 144, 60, 127});
        a2.setMidiMessage ({10, 144, 60, 127});
        CHECK_EQ (a1 == a2, true);
        CHECK_EQ (a1 != a2, false);
        a2.setMidiMessage ({10, 145, 60, 127});
        CHECK_EQ (a1 == a2, false);
        CHECK_EQ (a1 != a2, true);
        
        a1.setBool (true);
        a2.setBool (true);
        CHECK_EQ (a1 == a2, true);
        CHECK_EQ (a1 != a2, false);
        a2.setBool (false);
        CHECK_EQ (a1 == a2, false);
        CHECK_EQ (a1 != a2, true);
        
        a1.setBool (false);
        a2.setBool (false);
        CHECK_EQ (a1 == a2, true);
        CHECK_EQ (a1 != a2, false);
        a2.setBool (true);
        CHECK_EQ (a1 == a2, false);
        CHECK_EQ (a1 != a2, true);
        
        a1.setNil();
        a2.setNil();
        CHECK_EQ (a1 == a2, true);
        CHECK_EQ (a1 != a2, false);
        
        a1.setInfinitum();
        a2.setInfinitum();
        CHECK_EQ (a1 == a2, true);
        CHECK_EQ (a1 != a2, false);
        
        a1.setBeginArray();
        a2.setBeginArray();
        CHECK_EQ (a1 == a2, true);
        CHECK_EQ (a1 != a2, false);
        
        a1.setEndArray();
        a2.setEndArray ();
        CHECK_EQ (a1 == a2, true);
        CHECK_EQ (a1 != a2, false);
    }
}
//=============================================================
TEST_SUITE ("Argument behaviour")
{
    TEST_CASE ("Types are deduced from C++ values")
    {
        using osc::TypeTag;
        CHECK (osc::Argument().getType() == TypeTag::Null);
        CHECK (osc::Argument ("text").getType() == TypeTag::String);
        CHECK (osc::Argument (std::string ("text")).getType() == TypeTag::String);
        CHECK (osc::Argument (true).getType() == TypeTag::BoolTrue);
        CHECK (osc::Argument (false).getType() == TypeTag::BoolFalse);
        CHECK (osc::Argument ('c').getType() == TypeTag::Character);
        CHECK (osc::Argument (uint8_t { 200 }).getInt32() == 200);
        CHECK (osc::Argument (1).getType() == TypeTag::Int32);
        CHECK (osc::Argument (1LL).getType() == TypeTag::Int64);
        CHECK (osc::Argument (1.0f).getType() == TypeTag::Float32);
        CHECK (osc::Argument (1.0).getType() == TypeTag::Float64);
    }

    TEST_CASE ("Setting a value replaces the old one")
    {
        osc::Argument argument ("ab", 2);
        argument.setBlob ("cd", 2);
        CHECK (argument.getBlob() == osc::Blob { 'c', 'd' });
        argument.setInt32 (3);
        CHECK (argument.isInt32());
        CHECK_FALSE (argument.isBlob());
    }

    TEST_CASE ("Reading the wrong type throws")
    {
        CHECK_THROWS_AS (osc::Argument (1).getFloat32(), std::bad_variant_access);
        CHECK_THROWS_AS (osc::Argument (1).getString(), std::bad_variant_access);
        CHECK_THROWS_AS (osc::Argument ("text").getAlternateString(), std::bad_variant_access);
    }

    TEST_CASE ("Strings end at the first null character")
    {
        CHECK (osc::Argument (std::string ("ab\0cd", 5)).getString() == "ab");
    }

    TEST_CASE ("Blobs are printed as unsigned bytes")
    {
        CHECK (osc::Argument ("\xff\x01", 2).asString() == "blob[0xff,0x01]");
    }
}
