#include "doctest.h"
#include <OscContent.h>
#include <OscMessage.h>
#include <OscBundle.h>

//=============================================================
TEST_SUITE ("OscSlipTests")
{
    TEST_CASE ("OscSlipDecodeTests")
    {
        {
            char data[] = {0x2F,0x65,0x78,0x61,0x6D,0x70,0x6C,0x65,0x00,0x00,0x00,0x00,0x2C,0x00,0x00,0x00,static_cast<char>(0xC0)};
            const size_t decodedSize = OscContent::getSlipDecodedSize (data, sizeof(data));
            std::vector<char> rawOsc (decodedSize);
            
            CHECK_EQ (OscContent::slipDecode (data, sizeof (data), rawOsc.data()), decodedSize);
            CHECK_EQ (rawOsc.size(), 16);
            CHECK_EQ (OscContent::encodedContentIsMessage (rawOsc.data()), true);
            OscMessage m = OscMessage::createFromEncodedData (rawOsc.data(), rawOsc.size());
            CHECK_EQ (m.isValid(), true);
            CHECK_EQ (m.getAddressPattern(), "/example");
        }
        
        {
            OscMessage m ("/example");
            std::vector<char> rawOsc (m.getEncodedSize());
            m.encode (rawOsc.data(), rawOsc.size());
            size_t slipSize = OscContent::getSlipEncodedSize (rawOsc.data(), rawOsc.size());
            std::vector<char> slipOsc (slipSize);
            CHECK_EQ (OscContent::slipEncode (rawOsc.data(), rawOsc.size(), slipOsc.data()), slipSize);
            char data[] = {0x2F,0x65,0x78,0x61,0x6D,0x70,0x6C,0x65,0x00,0x00,0x00,0x00,0x2C,0x00,0x00,0x00,static_cast<char>(0xC0)};
            for (int i = 0; i < sizeof (data); i++)
                CHECK_EQ (slipOsc[i], data[i]);
        }
        {
            char data[] = {0x23,0x62,0x75,0x6E,0x64,0x6C,0x65,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x70,0x23,0x62,0x75,0x6E,0x64,0x6C,0x65,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x2C,0x2F,0x74,0x00,0x00,0x2C,0x69,0x68,0x66,0x64,0x73,0x00,0x00,0x00,0x00,0x00,static_cast<char>(0xDD),0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x02,0x40,0x40,0x00,0x00,0x40,0x10,0x00,0x00,0x00,0x00,0x00,0x00,0x42,0x6F,0x6F,0x6D,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x2C,0x2F,0x74,0x00,0x00,0x2C,0x69,0x68,0x66,0x64,0x73,0x00,0x00,0x00,0x00,0x00,static_cast<char>(0xDD),0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x02,0x40,0x40,0x00,0x00,0x40,0x10,0x00,0x00,0x00,0x00,0x00,0x00,0x42,0x6F,0x6F,0x6D,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x70,0x23,0x62,0x75,0x6E,0x64,0x6C,0x65,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x2C,0x2F,0x74,0x00,0x00,0x2C,0x69,0x68,0x66,0x64,0x73,0x00,0x00,0x00,0x00,0x00,static_cast<char>(0xDD),0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x02,0x40,0x40,0x00,0x00,0x40,0x10,0x00,0x00,0x00,0x00,0x00,0x00,0x42,0x6F,0x6F,0x6D,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x2C,0x2F,0x74,0x00,0x00,0x2C,0x69,0x68,0x66,0x64,0x73,0x00,0x00,0x00,0x00,0x00,static_cast<char>(0xDD),0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x02,0x40,0x40,0x00,0x00,0x40,0x10,0x00,0x00,0x00,0x00,0x00,0x00,0x42,0x6F,0x6F,0x6D,0x00,0x00,0x00,0x00,static_cast<char>(0xC0)};
            
            const size_t decodedSize = OscContent::getSlipDecodedSize (data, sizeof(data));
            std::vector<char> rawOsc (decodedSize);
            CHECK_EQ (OscContent::slipDecode (data, sizeof (data), rawOsc.data()), decodedSize);
            
            CHECK_EQ (OscContent::encodedContentIsMessage (rawOsc.data()), false);
            CHECK_EQ (OscContent::encodedContentIsBundle (rawOsc.data()), true);
            
            OscBundle b = OscBundle::createFromEncodedData (rawOsc.data(), rawOsc.size());
            CHECK_EQ (b.isValid(), true);
            CHECK_EQ (b.size(), 2);
            CHECK_EQ (b[0].isBundle(), true);
            CHECK_EQ (b[1].isBundle(), true);
            
            CHECK_EQ (b[0].getAsBundle().size(), 2);
            CHECK_EQ (b[1].getAsBundle().size(), 2);
            
            CHECK_EQ (b[0].getAsBundle()[0].isMessage(), true);
            CHECK_EQ (b[0].getAsBundle()[1].isMessage(), true);
            CHECK_EQ (b[1].getAsBundle()[0].isMessage(), true);
            CHECK_EQ (b[1].getAsBundle()[1].isMessage(), true);
            
            CHECK_EQ (b[0].getAsBundle()[0].getAsMessage().getAddressPattern(), "/t");
            CHECK_EQ (b[0].getAsBundle()[1].getAsMessage().getAddressPattern(), "/t");
            CHECK_EQ (b[1].getAsBundle()[0].getAsMessage().getAddressPattern(), "/t");
            CHECK_EQ (b[1].getAsBundle()[1].getAsMessage().getAddressPattern(), "/t");
            
            CHECK_EQ (b[0].getAsBundle()[0].getAsMessage().getNumberOfArguments(), 5);
            CHECK_EQ (b[0].getAsBundle()[1].getAsMessage().getNumberOfArguments(), 5);
            CHECK_EQ (b[1].getAsBundle()[0].getAsMessage().getNumberOfArguments(), 5);
            CHECK_EQ (b[1].getAsBundle()[1].getAsMessage().getNumberOfArguments(), 5);
            
            CHECK_EQ (b[0].getAsBundle()[0].getAsMessage()[0].getInt32(), 0xDD);
            CHECK_EQ (b[0].getAsBundle()[1].getAsMessage()[0].getInt32(), 0xDD);
            CHECK_EQ (b[1].getAsBundle()[0].getAsMessage()[0].getInt32(), 0xDD);
            CHECK_EQ (b[1].getAsBundle()[1].getAsMessage()[0].getInt32(), 0xDD);
            
            CHECK_EQ (b[0].getAsBundle()[0].getAsMessage()[1].getInt64(), 2);
            CHECK_EQ (b[0].getAsBundle()[1].getAsMessage()[1].getInt64(), 2);
            CHECK_EQ (b[1].getAsBundle()[0].getAsMessage()[1].getInt64(), 2);
            CHECK_EQ (b[1].getAsBundle()[1].getAsMessage()[1].getInt64(), 2);
            
            CHECK_EQ (b[0].getAsBundle()[0].getAsMessage()[2].getFloat32(), 3.f);
            CHECK_EQ (b[0].getAsBundle()[1].getAsMessage()[2].getFloat32(), 3.f);
            CHECK_EQ (b[1].getAsBundle()[0].getAsMessage()[2].getFloat32(), 3.f);
            CHECK_EQ (b[1].getAsBundle()[1].getAsMessage()[2].getFloat32(), 3.f);
            
            CHECK_EQ (b[0].getAsBundle()[0].getAsMessage()[3].getFloat64(), 4.0);
            CHECK_EQ (b[0].getAsBundle()[1].getAsMessage()[3].getFloat64(), 4.0);
            CHECK_EQ (b[1].getAsBundle()[0].getAsMessage()[3].getFloat64(), 4.0);
            CHECK_EQ (b[1].getAsBundle()[1].getAsMessage()[3].getFloat64(), 4.0);
            
            CHECK_EQ (b[0].getAsBundle()[0].getAsMessage()[4].getString(), "Boom");
            CHECK_EQ (b[0].getAsBundle()[1].getAsMessage()[4].getString(), "Boom");
            CHECK_EQ (b[1].getAsBundle()[0].getAsMessage()[4].getString(), "Boom");
            CHECK_EQ (b[1].getAsBundle()[1].getAsMessage()[4].getString(), "Boom");
        }
    }
}

