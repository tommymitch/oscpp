#include "doctest.h"
#include <OscBundle.h>

//=============================================================
TEST_SUITE ("OscBundleTests")
{
    TEST_CASE ("OscBundleDecodeTests")
    {
        {//valid but empty bundle
            char data[] = {0x23,0x62,0x75,0x6E,0x64,0x6C,0x65,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00};
            OscBundle b = OscBundle::createFromEncodedData (data, sizeof (data));
            CHECK_EQ (b.isEmpty(), true);
            CHECK_EQ (b.isValid(), true);
            CHECK_EQ (b.size(), 0);
        }
        {//invalid empty bundle
            char data[] = {0x23,0x62,0x75,0x6E,0x64,0x6C,0x65,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00};
            OscBundle b = OscBundle::createFromEncodedData (data, sizeof (data));
            CHECK_EQ (b.isValid(), false);
            CHECK_EQ (b.isEmpty(), true);
            CHECK_EQ (b.size(), 0);
        }
        {//bundle containing one message: /t
            char data[] = {0x23,0x62,0x75,0x6E,0x64,0x6C,0x65,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x08,0x2F,0x74,0x00,0x00,0x2C,0x00,0x00,0x00};
            
            OscBundle b = OscBundle::createFromEncodedData (data, sizeof (data));
            CHECK_EQ (b.isEmpty(), false);
            CHECK_EQ (b.size(), 1);
            OscMessage m (b[0].getAsMessage());
            CHECK_EQ (m.getAddressPattern(), "/t");
            CHECK_EQ (m.getNumberOfArguments(), 0);
        }
        {//bundle containing one message with 5 arguments: /t 1(int32) 2(int64) 3.f(float32) 4.0(float64) "Boom"(string)
            char data[] = {0x23,0x62,0x75,0x6E,0x64,0x6C,0x65,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x2C,0x2F,0x74,0x00,0x00,0x2C,0x69,0x68,0x66,0x64,0x73,0x00,0x00,0x00,0x00,0x00,0x01,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x02,0x40,0x40,0x00,0x00,0x40,0x10,0x00,0x00,0x00,0x00,0x00,0x00,0x42,0x6F,0x6F,0x6D,0x00,0x00,0x00,0x00};
            
            OscBundle b = OscBundle::createFromEncodedData (data, sizeof (data));
            CHECK_EQ (b.isEmpty(), false);
            CHECK_EQ (b.size(), 1);
            OscMessage m (b[0].getAsMessage());
            CHECK_EQ (m.getAddressPattern(), "/t");
            CHECK_EQ (m.getNumberOfArguments(), 5);
            CHECK_EQ (m[0].isInt32(), true);
            CHECK_EQ (m[0].getInt32(), 1);
            CHECK_EQ (m[1].isInt64(), true);
            CHECK_EQ (m[1].getInt64(), 2);
            CHECK_EQ (m[2].isFloat32(), true);
            CHECK_EQ (m[2].getFloat32(), 3.f);
            CHECK_EQ (m[3].isFloat64(), true);
            CHECK_EQ (m[3].getFloat64(), 4.0);
            CHECK_EQ (m[4].isString(), true);
            CHECK_EQ (m[4].getString(), "Boom");
        }
        {//bundle containing two messages both 5 arguments: /t 1(int32) 2(int64) 3.f(float32) 4.0(float64) "Boom"(string)
            char data[] = {0x23,0x62,0x75,0x6E,0x64,0x6C,0x65,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x2C,0x2F,0x74,0x00,0x00,0x2C,0x69,0x68,0x66,0x64,0x73,0x00,0x00,0x00,0x00,0x00,0x01,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x02,0x40,0x40,0x00,0x00,0x40,0x10,0x00,0x00,0x00,0x00,0x00,0x00,0x42,0x6F,0x6F,0x6D,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x2C,0x2F,0x74,0x00,0x00,0x2C,0x69,0x68,0x66,0x64,0x73,0x00,0x00,0x00,0x00,0x00,0x01,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x02,0x40,0x40,0x00,0x00,0x40,0x10,0x00,0x00,0x00,0x00,0x00,0x00,0x42,0x6F,0x6F,0x6D,0x00,0x00,0x00,0x00};
            OscBundle b = OscBundle::createFromEncodedData (data, sizeof (data));
            CHECK_EQ (b.isEmpty(), false);
            CHECK_EQ (b.size(), 2);
            OscMessage m (b[0].getAsMessage());
            CHECK_EQ (m.getAddressPattern(), "/t");
            CHECK_EQ (m.getNumberOfArguments(), 5);
            CHECK_EQ (m[0].isInt32(), true);
            CHECK_EQ (m[0].getInt32(), 1);
            CHECK_EQ (m[1].isInt64(), true);
            CHECK_EQ (m[1].getInt64(), 2);
            CHECK_EQ (m[2].isFloat32(), true);
            CHECK_EQ (m[2].getFloat32(), 3.f);
            CHECK_EQ (m[3].isFloat64(), true);
            CHECK_EQ (m[3].getFloat64(), 4.0);
            CHECK_EQ (m[4].isString(), true);
            CHECK_EQ (m[4].getString(), "Boom");
            OscMessage m2 (b[1].getAsMessage());
            CHECK_EQ (m2.getAddressPattern(), "/t");
            CHECK_EQ (m2.getNumberOfArguments(), 5);
            CHECK_EQ (m2[0].isInt32(), true);
            CHECK_EQ (m2[0].getInt32(), 1);
            CHECK_EQ (m2[1].isInt64(), true);
            CHECK_EQ (m2[1].getInt64(), 2);
            CHECK_EQ (m2[2].isFloat32(), true);
            CHECK_EQ (m2[2].getFloat32(), 3.f);
            CHECK_EQ (m2[3].isFloat64(), true);
            CHECK_EQ (m2[3].getFloat64(), 4.0);
            CHECK_EQ (m2[4].isString(), true);
            CHECK_EQ (m2[4].getString(), "Boom");
        }
        
        {//nested empty bundle
            char data[] = {0x23,0x62,0x75,0x6E,0x64,0x6C,0x65,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x10,0x23,0x62,0x75,0x6E,0x64,0x6C,0x65,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00};
            
            OscBundle b = OscBundle::createFromEncodedData (data, sizeof (data));
            CHECK_EQ (b.isValid(), true);
            CHECK_EQ (b.isEmpty(), false);
            CHECK_EQ (b.size(), 1);
            CHECK_EQ (b[0].isBundle(), true);
            OscBundle& bNest (b[0].getAsBundle());
            CHECK_EQ (bNest.isValid(), true);
            CHECK_EQ (bNest.isEmpty(), true);
        }
        
        {//bundle containing a bundle containing a message 5 arguments: /t 1(int32) 2(int64) 3.f(float32) 4.0(float64) "Boom"(string)
            char data[] = {0x23,0x62,0x75,0x6E,0x64,0x6C,0x65,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x40,0x23,0x62,0x75,0x6E,0x64,0x6C,0x65,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x2C,0x2F,0x74,0x00,0x00,0x2C,0x69,0x68,0x66,0x64,0x73,0x00,0x00,0x00,0x00,0x00,0x01,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x02,0x40,0x40,0x00,0x00,0x40,0x10,0x00,0x00,0x00,0x00,0x00,0x00,0x42,0x6F,0x6F,0x6D,0x00,0x00,0x00,0x00};
            
            OscBundle b = OscBundle::createFromEncodedData (data, sizeof (data));
            CHECK_EQ (b.isValid(), true);
            CHECK_EQ (b.isEmpty(), false);
            CHECK_EQ (b.size(), 1);
            CHECK_EQ (b[0].isBundle(), true);
            
            OscBundle& bNest (b[0].getAsBundle());
            CHECK_EQ (bNest.isValid(), true);
            CHECK_EQ (bNest.isEmpty(), false);
            CHECK_EQ (bNest.size(), 1);
            
            OscMessage& m (bNest[0].getAsMessage());
            CHECK_EQ (m.getAddressPattern(), "/t");
            CHECK_EQ (m.getNumberOfArguments(), 5);
            CHECK_EQ (m[0].isInt32(), true);
            CHECK_EQ (m[0].getInt32(), 1);
            CHECK_EQ (m[1].isInt64(), true);
            CHECK_EQ (m[1].getInt64(), 2);
            CHECK_EQ (m[2].isFloat32(), true);
            CHECK_EQ (m[2].getFloat32(), 3.f);
            CHECK_EQ (m[3].isFloat64(), true);
            CHECK_EQ (m[3].getFloat64(), 4.0);
            CHECK_EQ (m[4].isString(), true);
            CHECK_EQ (m[4].getString(), "Boom");
        }
        
        {//bundle containing a bundle containing a 2 messages each 5 arguments: /t 1(int32) 2(int64) 3.f(float32) 4.0(float64) "Boom"(string)
            char data[] = {0x23,0x62,0x75,0x6E,0x64,0x6C,0x65,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x70,0x23,0x62,0x75,0x6E,0x64,0x6C,0x65,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x2C,0x2F,0x74,0x00,0x00,0x2C,0x69,0x68,0x66,0x64,0x73,0x00,0x00,0x00,0x00,0x00,0x01,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x02,0x40,0x40,0x00,0x00,0x40,0x10,0x00,0x00,0x00,0x00,0x00,0x00,0x42,0x6F,0x6F,0x6D,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x2C,0x2F,0x74,0x00,0x00,0x2C,0x69,0x68,0x66,0x64,0x73,0x00,0x00,0x00,0x00,0x00,0x01,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x02,0x40,0x40,0x00,0x00,0x40,0x10,0x00,0x00,0x00,0x00,0x00,0x00,0x42,0x6F,0x6F,0x6D,0x00,0x00,0x00,0x00};
            
            OscBundle b = OscBundle::createFromEncodedData (data, sizeof (data));
            CHECK_EQ (b.isValid(), true);
            CHECK_EQ (b.isEmpty(), false);
            CHECK_EQ (b.size(), 1);
            CHECK_EQ (b[0].isBundle(), true);
            
            OscBundle& bNest (b[0].getAsBundle());
            CHECK_EQ (bNest.isValid(), true);
            CHECK_EQ (bNest.isEmpty(), false);
            CHECK_EQ (bNest.size(), 2);
            
            {
            OscMessage& m (bNest[0].getAsMessage());
            CHECK_EQ (m.getAddressPattern(), "/t");
            CHECK_EQ (m.getNumberOfArguments(), 5);
            CHECK_EQ (m[0].isInt32(), true);
            CHECK_EQ (m[0].getInt32(), 1);
            CHECK_EQ (m[1].isInt64(), true);
            CHECK_EQ (m[1].getInt64(), 2);
            CHECK_EQ (m[2].isFloat32(), true);
            CHECK_EQ (m[2].getFloat32(), 3.f);
            CHECK_EQ (m[3].isFloat64(), true);
            CHECK_EQ (m[3].getFloat64(), 4.0);
            CHECK_EQ (m[4].isString(), true);
            CHECK_EQ (m[4].getString(), "Boom");
            }
            
            OscMessage& m (bNest[1].getAsMessage());
            CHECK_EQ (m.getAddressPattern(), "/t");
            CHECK_EQ (m.getNumberOfArguments(), 5);
            CHECK_EQ (m[0].isInt32(), true);
            CHECK_EQ (m[0].getInt32(), 1);
            CHECK_EQ (m[1].isInt64(), true);
            CHECK_EQ (m[1].getInt64(), 2);
            CHECK_EQ (m[2].isFloat32(), true);
            CHECK_EQ (m[2].getFloat32(), 3.f);
            CHECK_EQ (m[3].isFloat64(), true);
            CHECK_EQ (m[3].getFloat64(), 4.0);
            CHECK_EQ (m[4].isString(), true);
            CHECK_EQ (m[4].getString(), "Boom");
        }
        
        {//bundle containing 2 bundles each containing 2 messages each 5 arguments: /t 1(int32) 2(int64) 3.f(float32) 4.0(float64) "Boom"(string)
            char data[] = {0x23,0x62,0x75,0x6E,0x64,0x6C,0x65,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x70,0x23,0x62,0x75,0x6E,0x64,0x6C,0x65,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x2C,0x2F,0x74,0x00,0x00,0x2C,0x69,0x68,0x66,0x64,0x73,0x00,0x00,0x00,0x00,0x00,0x01,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x02,0x40,0x40,0x00,0x00,0x40,0x10,0x00,0x00,0x00,0x00,0x00,0x00,0x42,0x6F,0x6F,0x6D,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x2C,0x2F,0x74,0x00,0x00,0x2C,0x69,0x68,0x66,0x64,0x73,0x00,0x00,0x00,0x00,0x00,0x01,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x02,0x40,0x40,0x00,0x00,0x40,0x10,0x00,0x00,0x00,0x00,0x00,0x00,0x42,0x6F,0x6F,0x6D,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x70,0x23,0x62,0x75,0x6E,0x64,0x6C,0x65,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x2C,0x2F,0x74,0x00,0x00,0x2C,0x69,0x68,0x66,0x64,0x73,0x00,0x00,0x00,0x00,0x00,0x01,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x02,0x40,0x40,0x00,0x00,0x40,0x10,0x00,0x00,0x00,0x00,0x00,0x00,0x42,0x6F,0x6F,0x6D,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x2C,0x2F,0x74,0x00,0x00,0x2C,0x69,0x68,0x66,0x64,0x73,0x00,0x00,0x00,0x00,0x00,0x01,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x02,0x40,0x40,0x00,0x00,0x40,0x10,0x00,0x00,0x00,0x00,0x00,0x00,0x42,0x6F,0x6F,0x6D,0x00,0x00,0x00,0x00};
            
            OscBundle b = OscBundle::createFromEncodedData (data, sizeof (data));
            CHECK_EQ (b.isValid(), true);
            CHECK_EQ (b.isEmpty(), false);
            CHECK_EQ (b.size(), 2);
            CHECK_EQ (b[0].isBundle(), true);
            
            {
                OscBundle& bNest (b[0].getAsBundle());
                CHECK_EQ (bNest.isValid(), true);
                CHECK_EQ (bNest.isEmpty(), false);
                CHECK_EQ (bNest.size(), 2);
                
                {
                    OscMessage& m (bNest[0].getAsMessage());
                    CHECK_EQ (m.getAddressPattern(), "/t");
                    CHECK_EQ (m.getNumberOfArguments(), 5);
                    CHECK_EQ (m[0].isInt32(), true);
                    CHECK_EQ (m[0].getInt32(), 1);
                    CHECK_EQ (m[1].isInt64(), true);
                    CHECK_EQ (m[1].getInt64(), 2);
                    CHECK_EQ (m[2].isFloat32(), true);
                    CHECK_EQ (m[2].getFloat32(), 3.f);
                    CHECK_EQ (m[3].isFloat64(), true);
                    CHECK_EQ (m[3].getFloat64(), 4.0);
                    CHECK_EQ (m[4].isString(), true);
                    CHECK_EQ (m[4].getString(), "Boom");
                }
                
                OscMessage& m (bNest[1].getAsMessage());
                CHECK_EQ (m.getAddressPattern(), "/t");
                CHECK_EQ (m.getNumberOfArguments(), 5);
                CHECK_EQ (m[0].isInt32(), true);
                CHECK_EQ (m[0].getInt32(), 1);
                CHECK_EQ (m[1].isInt64(), true);
                CHECK_EQ (m[1].getInt64(), 2);
                CHECK_EQ (m[2].isFloat32(), true);
                CHECK_EQ (m[2].getFloat32(), 3.f);
                CHECK_EQ (m[3].isFloat64(), true);
                CHECK_EQ (m[3].getFloat64(), 4.0);
                CHECK_EQ (m[4].isString(), true);
                CHECK_EQ (m[4].getString(), "Boom");
            }
            {
                OscBundle& bNest (b[1].getAsBundle());
                CHECK_EQ (bNest.isValid(), true);
                CHECK_EQ (bNest.isEmpty(), false);
                CHECK_EQ (bNest.size(), 2);
                
                {
                    OscMessage& m (bNest[0].getAsMessage());
                    CHECK_EQ (m.getAddressPattern(), "/t");
                    CHECK_EQ (m.getNumberOfArguments(), 5);
                    CHECK_EQ (m[0].isInt32(), true);
                    CHECK_EQ (m[0].getInt32(), 1);
                    CHECK_EQ (m[1].isInt64(), true);
                    CHECK_EQ (m[1].getInt64(), 2);
                    CHECK_EQ (m[2].isFloat32(), true);
                    CHECK_EQ (m[2].getFloat32(), 3.f);
                    CHECK_EQ (m[3].isFloat64(), true);
                    CHECK_EQ (m[3].getFloat64(), 4.0);
                    CHECK_EQ (m[4].isString(), true);
                    CHECK_EQ (m[4].getString(), "Boom");
                }
                
                OscMessage& m (bNest[1].getAsMessage());
                CHECK_EQ (m.getAddressPattern(), "/t");
                CHECK_EQ (m.getNumberOfArguments(), 5);
                CHECK_EQ (m[0].isInt32(), true);
                CHECK_EQ (m[0].getInt32(), 1);
                CHECK_EQ (m[1].isInt64(), true);
                CHECK_EQ (m[1].getInt64(), 2);
                CHECK_EQ (m[2].isFloat32(), true);
                CHECK_EQ (m[2].getFloat32(), 3.f);
                CHECK_EQ (m[3].isFloat64(), true);
                CHECK_EQ (m[3].getFloat64(), 4.0);
                CHECK_EQ (m[4].isString(), true);
                CHECK_EQ (m[4].getString(), "Boom");
            }
        }
    }

    TEST_CASE ("OscBundleEncodeTests")
    {
        {
            OscBundle b;
            CHECK_EQ (b.isBundle(), true);
            CHECK_EQ (b.isEmpty(), true);
            CHECK_EQ (b.isValid(), true);
            char data[] = {0x23,0x62,0x75,0x6E,0x64,0x6C,0x65,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00};
            std::vector<char> encodedData (sizeof (data));
            const size_t bytesWritten = b.encode (encodedData.data(), encodedData.size());
            CHECK_EQ (sizeof (data), bytesWritten);
            CHECK_EQ (sizeof (data), encodedData.size());
            CHECK_EQ (sizeof (data), b.getEncodedSize());
            for (int i = 0; i < sizeof (data); i++)
                CHECK_EQ (data[i], encodedData[i]);
        }
        
        {
            OscMessage m ("/t");
            OscBundle b;
            b.addMessage (m);
            
            CHECK_EQ (b.size(), 1);
            CHECK_EQ (b[0].isMessage(), true);
            CHECK_EQ (b[0].getAsMessage().getAddressPattern(), "/t");
            CHECK_EQ (b[0].getAsMessage().getNumberOfArguments(), 0);
            
            char data[] = {0x23,0x62,0x75,0x6E,0x64,0x6C,0x65,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x08,0x2F,0x74,0x00,0x00,0x2C,0x00,0x00,0x00};

            std::vector<char> encodedData (sizeof (data));
            const size_t bytesWritten = b.encode (encodedData.data(), encodedData.size());
            
            CHECK_EQ (sizeof (data), bytesWritten);
            CHECK_EQ (sizeof (data), encodedData.size());
            CHECK_EQ (sizeof (data), b.getEncodedSize());
            for (int i = 0; i < sizeof (data); i++)
                CHECK_EQ (data[i], encodedData[i]);
        }

        {//bundle containing one message with 5 arguments: /t 1(int32) 2(int64) 3.f(float32) 4.0(float64) "Boom"(string)
            {
                OscMessage m ("/t");
                m.addInt32 (1);
                m.addInt64 (2);
                m.addFloat32 (3.f);
                m.addFloat64 (4.0);
                m.addString ("Boom");
                OscBundle b;
                b.addMessage (m);
                
                CHECK_EQ (b.size(), 1);
                CHECK_EQ (b[0].isMessage(), true);
                CHECK_EQ (b[0].getAsMessage().getAddressPattern(), "/t");
                CHECK_EQ (b[0].getAsMessage().getNumberOfArguments(), 5);
                CHECK_EQ (b[0].getAsMessage()[0].isInt32(), true);
                CHECK_EQ (b[0].getAsMessage()[1].isInt64(), true);
                CHECK_EQ (b[0].getAsMessage()[2].isFloat32(), true);
                CHECK_EQ (b[0].getAsMessage()[3].isFloat64(), true);
                CHECK_EQ (b[0].getAsMessage()[4].isString(), true);
                
                CHECK_EQ (b[0].getAsMessage()[0].getInt32(), 1);
                CHECK_EQ (b[0].getAsMessage()[1].getInt64(), 2);
                CHECK_EQ (b[0].getAsMessage()[2].getFloat32(), 3.f);
                CHECK_EQ (b[0].getAsMessage()[3].getFloat64(), 4.0);
                CHECK_EQ (b[0].getAsMessage()[4].getString(), "Boom");
                
                char data[] = {0x23,0x62,0x75,0x6E,0x64,0x6C,0x65,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x2C,0x2F,0x74,0x00,0x00,0x2C,0x69,0x68,0x66,0x64,0x73,0x00,0x00,0x00,0x00,0x00,0x01,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x02,0x40,0x40,0x00,0x00,0x40,0x10,0x00,0x00,0x00,0x00,0x00,0x00,0x42,0x6F,0x6F,0x6D,0x00,0x00,0x00,0x00};
                
                std::vector<char> encodedData (sizeof (data));
                const size_t bytesWritten = b.encode (encodedData.data(), encodedData.size());
                
                CHECK_EQ (sizeof (data), bytesWritten);
                CHECK_EQ (sizeof (data), encodedData.size());
                CHECK_EQ (sizeof (data), b.getEncodedSize());
                for (int i = 0; i < sizeof (data); i++)
                    CHECK_EQ (data[i], encodedData[i]);
            }
        }
        
        {//bundle containing two messages both 5 arguments: /t 1(int32) 2(int64) 2.f(float32) 4.0(float64) "Boom"(string)
            OscMessage m ("/t");
            m.addInt32 (1);
            m.addInt64 (2);
            m.addFloat32 (3.f);
            m.addFloat64 (4.0);
            m.addString ("Boom");
            OscBundle b;
            b.addMessage (m);
            b.addMessage (m);
            
            CHECK_EQ (b.size(), 2);
            CHECK_EQ (b[0].isMessage(), true);
            CHECK_EQ (b[0].getAsMessage().getAddressPattern(), "/t");
            CHECK_EQ (b[0].getAsMessage().getNumberOfArguments(), 5);
            CHECK_EQ (b[0].getAsMessage()[0].isInt32(), true);
            CHECK_EQ (b[0].getAsMessage()[1].isInt64(), true);
            CHECK_EQ (b[0].getAsMessage()[2].isFloat32(), true);
            CHECK_EQ (b[0].getAsMessage()[3].isFloat64(), true);
            CHECK_EQ (b[0].getAsMessage()[4].isString(), true);
            
            CHECK_EQ (b[0].getAsMessage()[0].getInt32(), 1);
            CHECK_EQ (b[0].getAsMessage()[1].getInt64(), 2);
            CHECK_EQ (b[0].getAsMessage()[2].getFloat32(), 3.f);
            CHECK_EQ (b[0].getAsMessage()[3].getFloat64(), 4.0);
            CHECK_EQ (b[0].getAsMessage()[4].getString(), "Boom");
            
            CHECK_EQ (b[1].isMessage(), true);
            CHECK_EQ (b[1].getAsMessage().getAddressPattern(), "/t");
            CHECK_EQ (b[1].getAsMessage().getNumberOfArguments(), 5);
            CHECK_EQ (b[1].getAsMessage()[0].isInt32(), true);
            CHECK_EQ (b[1].getAsMessage()[1].isInt64(), true);
            CHECK_EQ (b[1].getAsMessage()[2].isFloat32(), true);
            CHECK_EQ (b[1].getAsMessage()[3].isFloat64(), true);
            CHECK_EQ (b[1].getAsMessage()[4].isString(), true);
            
            CHECK_EQ (b[1].getAsMessage()[0].getInt32(), 1);
            CHECK_EQ (b[1].getAsMessage()[1].getInt64(), 2);
            CHECK_EQ (b[1].getAsMessage()[2].getFloat32(), 3.f);
            CHECK_EQ (b[1].getAsMessage()[3].getFloat64(), 4.0);
            CHECK_EQ (b[1].getAsMessage()[4].getString(), "Boom");

            
            char data[] = {0x23,0x62,0x75,0x6E,0x64,0x6C,0x65,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x2C,0x2F,0x74,0x00,0x00,0x2C,0x69,0x68,0x66,0x64,0x73,0x00,0x00,0x00,0x00,0x00,0x01,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x02,0x40,0x40,0x00,0x00,0x40,0x10,0x00,0x00,0x00,0x00,0x00,0x00,0x42,0x6F,0x6F,0x6D,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x2C,0x2F,0x74,0x00,0x00,0x2C,0x69,0x68,0x66,0x64,0x73,0x00,0x00,0x00,0x00,0x00,0x01,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x02,0x40,0x40,0x00,0x00,0x40,0x10,0x00,0x00,0x00,0x00,0x00,0x00,0x42,0x6F,0x6F,0x6D,0x00,0x00,0x00,0x00};
            
            std::vector<char> encodedData (sizeof (data));
            const size_t bytesWritten = b.encode (encodedData.data(), encodedData.size());
            
            CHECK_EQ (sizeof (data), bytesWritten);
            CHECK_EQ (sizeof (data), encodedData.size());
            CHECK_EQ (sizeof (data), b.getEncodedSize());
            for (int i = 0; i < sizeof (data); i++)
                CHECK_EQ (data[i], encodedData[i]);
        }
        
        {//nested empty bundle
            OscBundle bToAdd;
            OscBundle b;
            b.addBundle (bToAdd);
            
            CHECK_EQ (b.isValid(), true);
            CHECK_EQ (b.isEmpty(), false);
            CHECK_EQ (b.size(), 1);
            CHECK_EQ (b[0].isBundle(), true);
            OscBundle& bNest (b[0].getAsBundle());
            CHECK_EQ (bNest.isValid(), true);
            CHECK_EQ (bNest.isEmpty(), true);
            
            char data[] = {0x23,0x62,0x75,0x6E,0x64,0x6C,0x65,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x10,0x23,0x62,0x75,0x6E,0x64,0x6C,0x65,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00};
            
            std::vector<char> encodedData (sizeof (data));
            const size_t bytesWritten = b.encode (encodedData.data(), encodedData.size());
            
            CHECK_EQ (sizeof (data), bytesWritten);
            CHECK_EQ (sizeof (data), encodedData.size());
            CHECK_EQ (sizeof (data), b.getEncodedSize());
            for (int i = 0; i < sizeof (data); i++)
                CHECK_EQ (data[i], encodedData[i]);
        }
        
        {//bundle containing a bundle containing a message 5 arguments: /t 1(int32) 2(int64) 3.f(float32) 4.0(float64) "Boom"(string)
            OscMessage mToAdd ("/t");
            mToAdd.addInt32 (1);
            mToAdd.addInt64 (2);
            mToAdd.addFloat32 (3.f);
            mToAdd.addFloat64 (4.0);
            mToAdd.addString ("Boom");
            OscBundle bToAdd;
            bToAdd.addMessage (mToAdd);
            OscBundle b;
            b.addBundle (bToAdd);
            
            CHECK_EQ (b.size(), 1);
            CHECK_EQ (b[0].isMessage(), false);
            CHECK_EQ (b[0].isBundle(), true);
            CHECK_EQ (b[0].getAsBundle()[0].isBundle(), false);
            CHECK_EQ (b[0].getAsBundle()[0].isMessage(), true);
            
            CHECK_EQ (b[0].getAsBundle().size(), 1);
            
            CHECK_EQ (b[0].getAsBundle()[0].getAsMessage().getAddressPattern(), "/t");
            CHECK_EQ (b[0].getAsBundle()[0].getAsMessage().getNumberOfArguments(), 5);
            CHECK_EQ (b[0].getAsBundle()[0].getAsMessage()[0].isInt32(), true);
            CHECK_EQ (b[0].getAsBundle()[0].getAsMessage()[1].isInt64(), true);
            CHECK_EQ (b[0].getAsBundle()[0].getAsMessage()[2].isFloat32(), true);
            CHECK_EQ (b[0].getAsBundle()[0].getAsMessage()[3].isFloat64(), true);
            CHECK_EQ (b[0].getAsBundle()[0].getAsMessage()[4].isString(), true);
            
            CHECK_EQ (b[0].getAsBundle()[0].getAsMessage()[0].getInt32(), 1);
            CHECK_EQ (b[0].getAsBundle()[0].getAsMessage()[1].getInt64(), 2);
            CHECK_EQ (b[0].getAsBundle()[0].getAsMessage()[2].getFloat32(), 3.f);
            CHECK_EQ (b[0].getAsBundle()[0].getAsMessage()[3].getFloat64(), 4.0);
            CHECK_EQ (b[0].getAsBundle()[0].getAsMessage()[4].getString(), "Boom");
            
            char data[] = {0x23,0x62,0x75,0x6E,0x64,0x6C,0x65,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x40,0x23,0x62,0x75,0x6E,0x64,0x6C,0x65,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x2C,0x2F,0x74,0x00,0x00,0x2C,0x69,0x68,0x66,0x64,0x73,0x00,0x00,0x00,0x00,0x00,0x01,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x02,0x40,0x40,0x00,0x00,0x40,0x10,0x00,0x00,0x00,0x00,0x00,0x00,0x42,0x6F,0x6F,0x6D,0x00,0x00,0x00,0x00};
            
            std::vector<char> encodedData (sizeof (data));
            const size_t bytesWritten = b.encode (encodedData.data(), encodedData.size());
            
            CHECK_EQ (sizeof (data), bytesWritten);
            CHECK_EQ (sizeof (data), encodedData.size());
            CHECK_EQ (sizeof (data), b.getEncodedSize());
            for (int i = 0; i < sizeof (data); i++)
                CHECK_EQ (data[i], encodedData[i]);
        }
        
        {//bundle containing a bundle containing a 2 messages each 5 arguments: /t 1(int32) 2(int64) 3.f(float32) 4.0(float64) "Boom"(string)
            OscMessage mToAdd ("/t");
            mToAdd.addInt32 (1);
            mToAdd.addInt64 (2);
            mToAdd.addFloat32 (3.f);
            mToAdd.addFloat64 (4.0);
            mToAdd.addString ("Boom");
            OscBundle bToAdd;
            bToAdd.addMessage (mToAdd);
            bToAdd.addMessage (mToAdd);
            OscBundle b;
            b.addBundle (bToAdd);
            
            CHECK_EQ (b.size(), 1);
            CHECK_EQ (b[0].isMessage(), false);
            CHECK_EQ (b[0].isBundle(), true);
            CHECK_EQ (b[0].getAsBundle()[0].isBundle(), false);
            CHECK_EQ (b[0].getAsBundle()[0].isMessage(), true);
            CHECK_EQ (b[0].getAsBundle()[1].isBundle(), false);
            CHECK_EQ (b[0].getAsBundle()[1].isMessage(), true);
            
            CHECK_EQ (b[0].getAsBundle().size(), 2);
            
            CHECK_EQ (b[0].getAsBundle()[0].getAsMessage().getAddressPattern(), "/t");
            CHECK_EQ (b[0].getAsBundle()[0].getAsMessage().getNumberOfArguments(), 5);
            CHECK_EQ (b[0].getAsBundle()[0].getAsMessage()[0].isInt32(), true);
            CHECK_EQ (b[0].getAsBundle()[0].getAsMessage()[1].isInt64(), true);
            CHECK_EQ (b[0].getAsBundle()[0].getAsMessage()[2].isFloat32(), true);
            CHECK_EQ (b[0].getAsBundle()[0].getAsMessage()[3].isFloat64(), true);
            CHECK_EQ (b[0].getAsBundle()[0].getAsMessage()[4].isString(), true);
            
            CHECK_EQ (b[0].getAsBundle()[0].getAsMessage()[0].getInt32(), 1);
            CHECK_EQ (b[0].getAsBundle()[0].getAsMessage()[1].getInt64(), 2);
            CHECK_EQ (b[0].getAsBundle()[0].getAsMessage()[2].getFloat32(), 3.f);
            CHECK_EQ (b[0].getAsBundle()[0].getAsMessage()[3].getFloat64(), 4.0);
            CHECK_EQ (b[0].getAsBundle()[0].getAsMessage()[4].getString(), "Boom");
            
            CHECK_EQ (b[0].getAsBundle()[1].getAsMessage().getAddressPattern(), "/t");
            CHECK_EQ (b[0].getAsBundle()[1].getAsMessage().getNumberOfArguments(), 5);
            CHECK_EQ (b[0].getAsBundle()[1].getAsMessage()[0].isInt32(), true);
            CHECK_EQ (b[0].getAsBundle()[1].getAsMessage()[1].isInt64(), true);
            CHECK_EQ (b[0].getAsBundle()[1].getAsMessage()[2].isFloat32(), true);
            CHECK_EQ (b[0].getAsBundle()[1].getAsMessage()[3].isFloat64(), true);
            CHECK_EQ (b[0].getAsBundle()[1].getAsMessage()[4].isString(), true);
            
            CHECK_EQ (b[0].getAsBundle()[1].getAsMessage()[0].getInt32(), 1);
            CHECK_EQ (b[0].getAsBundle()[1].getAsMessage()[1].getInt64(), 2);
            CHECK_EQ (b[0].getAsBundle()[1].getAsMessage()[2].getFloat32(), 3.f);
            CHECK_EQ (b[0].getAsBundle()[1].getAsMessage()[3].getFloat64(), 4.0);
            CHECK_EQ (b[0].getAsBundle()[1].getAsMessage()[4].getString(), "Boom");
            
            char data[] = {0x23,0x62,0x75,0x6E,0x64,0x6C,0x65,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x70,0x23,0x62,0x75,0x6E,0x64,0x6C,0x65,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x2C,0x2F,0x74,0x00,0x00,0x2C,0x69,0x68,0x66,0x64,0x73,0x00,0x00,0x00,0x00,0x00,0x01,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x02,0x40,0x40,0x00,0x00,0x40,0x10,0x00,0x00,0x00,0x00,0x00,0x00,0x42,0x6F,0x6F,0x6D,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x2C,0x2F,0x74,0x00,0x00,0x2C,0x69,0x68,0x66,0x64,0x73,0x00,0x00,0x00,0x00,0x00,0x01,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x02,0x40,0x40,0x00,0x00,0x40,0x10,0x00,0x00,0x00,0x00,0x00,0x00,0x42,0x6F,0x6F,0x6D,0x00,0x00,0x00,0x00};
            
            std::vector<char> encodedData (sizeof (data));
            const size_t bytesWritten = b.encode (encodedData.data(), encodedData.size());
            
            CHECK_EQ (sizeof (data), bytesWritten);
            CHECK_EQ (sizeof (data), encodedData.size());
            CHECK_EQ (sizeof (data), b.getEncodedSize());
            for (int i = 0; i < sizeof (data); i++)
                CHECK_EQ (data[i], encodedData[i]);
        }
        
        {//bundle containing 2 bundles each containing 2 messages each 5 arguments: /t 1(int32) 2(int64) 3.f(float32) 4.0(float64) "Boom"(string)
            OscMessage mToAdd ("/t");
            mToAdd.addInt32 (1);
            mToAdd.addInt64 (2);
            mToAdd.addFloat32 (3.f);
            mToAdd.addFloat64 (4.0);
            mToAdd.addString ("Boom");
            OscBundle bToAdd;
            bToAdd.addMessage (mToAdd);
            bToAdd.addMessage (mToAdd);
            OscBundle b;
            b.addBundle (bToAdd);
            b.addBundle (bToAdd);
            
            CHECK_EQ (b.size(), 2);
            CHECK_EQ (b[0].isMessage(), false);
            CHECK_EQ (b[0].isBundle(), true);
            CHECK_EQ (b[0].getAsBundle()[0].isBundle(), false);
            CHECK_EQ (b[0].getAsBundle()[0].isMessage(), true);
            CHECK_EQ (b[0].getAsBundle()[1].isBundle(), false);
            CHECK_EQ (b[0].getAsBundle()[1].isMessage(), true);
            
            CHECK_EQ (b[1].isMessage(), false);
            CHECK_EQ (b[1].isBundle(), true);
            CHECK_EQ (b[1].getAsBundle()[0].isBundle(), false);
            CHECK_EQ (b[1].getAsBundle()[0].isMessage(), true);
            CHECK_EQ (b[1].getAsBundle()[1].isBundle(), false);
            CHECK_EQ (b[1].getAsBundle()[1].isMessage(), true);
            
            CHECK_EQ (b[0].getAsBundle().size(), 2);
            CHECK_EQ (b[1].getAsBundle().size(), 2);
            
            CHECK_EQ (b[0].getAsBundle()[0].getAsMessage().getAddressPattern(), "/t");
            CHECK_EQ (b[0].getAsBundle()[0].getAsMessage().getNumberOfArguments(), 5);
            CHECK_EQ (b[0].getAsBundle()[0].getAsMessage()[0].isInt32(), true);
            CHECK_EQ (b[0].getAsBundle()[0].getAsMessage()[1].isInt64(), true);
            CHECK_EQ (b[0].getAsBundle()[0].getAsMessage()[2].isFloat32(), true);
            CHECK_EQ (b[0].getAsBundle()[0].getAsMessage()[3].isFloat64(), true);
            CHECK_EQ (b[0].getAsBundle()[0].getAsMessage()[4].isString(), true);
            
            CHECK_EQ (b[0].getAsBundle()[0].getAsMessage()[0].getInt32(), 1);
            CHECK_EQ (b[0].getAsBundle()[0].getAsMessage()[1].getInt64(), 2);
            CHECK_EQ (b[0].getAsBundle()[0].getAsMessage()[2].getFloat32(), 3.f);
            CHECK_EQ (b[0].getAsBundle()[0].getAsMessage()[3].getFloat64(), 4.0);
            CHECK_EQ (b[0].getAsBundle()[0].getAsMessage()[4].getString(), "Boom");
            
            CHECK_EQ (b[0].getAsBundle()[1].getAsMessage().getAddressPattern(), "/t");
            CHECK_EQ (b[0].getAsBundle()[1].getAsMessage().getNumberOfArguments(), 5);
            CHECK_EQ (b[0].getAsBundle()[1].getAsMessage()[0].isInt32(), true);
            CHECK_EQ (b[0].getAsBundle()[1].getAsMessage()[1].isInt64(), true);
            CHECK_EQ (b[0].getAsBundle()[1].getAsMessage()[2].isFloat32(), true);
            CHECK_EQ (b[0].getAsBundle()[1].getAsMessage()[3].isFloat64(), true);
            CHECK_EQ (b[0].getAsBundle()[1].getAsMessage()[4].isString(), true);
            
            CHECK_EQ (b[0].getAsBundle()[1].getAsMessage()[0].getInt32(), 1);
            CHECK_EQ (b[0].getAsBundle()[1].getAsMessage()[1].getInt64(), 2);
            CHECK_EQ (b[0].getAsBundle()[1].getAsMessage()[2].getFloat32(), 3.f);
            CHECK_EQ (b[0].getAsBundle()[1].getAsMessage()[3].getFloat64(), 4.0);
            CHECK_EQ (b[0].getAsBundle()[1].getAsMessage()[4].getString(), "Boom");
            
            CHECK_EQ (b[1].getAsBundle()[0].getAsMessage().getAddressPattern(), "/t");
            CHECK_EQ (b[1].getAsBundle()[0].getAsMessage().getNumberOfArguments(), 5);
            CHECK_EQ (b[1].getAsBundle()[0].getAsMessage()[0].isInt32(), true);
            CHECK_EQ (b[1].getAsBundle()[0].getAsMessage()[1].isInt64(), true);
            CHECK_EQ (b[1].getAsBundle()[0].getAsMessage()[2].isFloat32(), true);
            CHECK_EQ (b[1].getAsBundle()[0].getAsMessage()[3].isFloat64(), true);
            CHECK_EQ (b[1].getAsBundle()[0].getAsMessage()[4].isString(), true);
            
            CHECK_EQ (b[1].getAsBundle()[0].getAsMessage()[0].getInt32(), 1);
            CHECK_EQ (b[1].getAsBundle()[0].getAsMessage()[1].getInt64(), 2);
            CHECK_EQ (b[1].getAsBundle()[0].getAsMessage()[2].getFloat32(), 3.f);
            CHECK_EQ (b[1].getAsBundle()[0].getAsMessage()[3].getFloat64(), 4.0);
            CHECK_EQ (b[1].getAsBundle()[0].getAsMessage()[4].getString(), "Boom");
            
            CHECK_EQ (b[1].getAsBundle()[1].getAsMessage().getAddressPattern(), "/t");
            CHECK_EQ (b[1].getAsBundle()[1].getAsMessage().getNumberOfArguments(), 5);
            CHECK_EQ (b[1].getAsBundle()[1].getAsMessage()[0].isInt32(), true);
            CHECK_EQ (b[1].getAsBundle()[1].getAsMessage()[1].isInt64(), true);
            CHECK_EQ (b[1].getAsBundle()[1].getAsMessage()[2].isFloat32(), true);
            CHECK_EQ (b[1].getAsBundle()[1].getAsMessage()[3].isFloat64(), true);
            CHECK_EQ (b[1].getAsBundle()[1].getAsMessage()[4].isString(), true);
            
            CHECK_EQ (b[1].getAsBundle()[1].getAsMessage()[0].getInt32(), 1);
            CHECK_EQ (b[1].getAsBundle()[1].getAsMessage()[1].getInt64(), 2);
            CHECK_EQ (b[1].getAsBundle()[1].getAsMessage()[2].getFloat32(), 3.f);
            CHECK_EQ (b[1].getAsBundle()[1].getAsMessage()[3].getFloat64(), 4.0);
            CHECK_EQ (b[1].getAsBundle()[1].getAsMessage()[4].getString(), "Boom");
            
            char data[] = {0x23,0x62,0x75,0x6E,0x64,0x6C,0x65,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x70,0x23,0x62,0x75,0x6E,0x64,0x6C,0x65,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x2C,0x2F,0x74,0x00,0x00,0x2C,0x69,0x68,0x66,0x64,0x73,0x00,0x00,0x00,0x00,0x00,0x01,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x02,0x40,0x40,0x00,0x00,0x40,0x10,0x00,0x00,0x00,0x00,0x00,0x00,0x42,0x6F,0x6F,0x6D,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x2C,0x2F,0x74,0x00,0x00,0x2C,0x69,0x68,0x66,0x64,0x73,0x00,0x00,0x00,0x00,0x00,0x01,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x02,0x40,0x40,0x00,0x00,0x40,0x10,0x00,0x00,0x00,0x00,0x00,0x00,0x42,0x6F,0x6F,0x6D,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x70,0x23,0x62,0x75,0x6E,0x64,0x6C,0x65,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x2C,0x2F,0x74,0x00,0x00,0x2C,0x69,0x68,0x66,0x64,0x73,0x00,0x00,0x00,0x00,0x00,0x01,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x02,0x40,0x40,0x00,0x00,0x40,0x10,0x00,0x00,0x00,0x00,0x00,0x00,0x42,0x6F,0x6F,0x6D,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x2C,0x2F,0x74,0x00,0x00,0x2C,0x69,0x68,0x66,0x64,0x73,0x00,0x00,0x00,0x00,0x00,0x01,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x02,0x40,0x40,0x00,0x00,0x40,0x10,0x00,0x00,0x00,0x00,0x00,0x00,0x42,0x6F,0x6F,0x6D,0x00,0x00,0x00,0x00};
            
            std::vector<char> encodedData (sizeof (data));
            const size_t bytesWritten = b.encode (encodedData.data(), encodedData.size());
            
            CHECK_EQ (sizeof (data), bytesWritten);
            CHECK_EQ (sizeof (data), encodedData.size());
            CHECK_EQ (sizeof (data), b.getEncodedSize());
            for (int i = 0; i < sizeof (data); i++)
                CHECK_EQ (data[i], encodedData[i]);
        }
    }

    TEST_CASE ("OscBundleCopyAssignMoveTests")
    {
        {//copy bundle containing 2 message then bundle containing 2 bundles each containing 2 messages messages all have 5 arguments: /t 1(int32) 2(int64) 3.f(float32) 4.0(float64) "Boom"(string)
            OscMessage m ("/t");
            m.addInt32 (1);
            m.addInt64 (2);
            m.addFloat32 (3.f);
            m.addFloat64 (4.0);
            m.addString ("Boom");
            OscBundle bCmm;
            bCmm.addMessage (m);
            bCmm.addMessage (m);
            
            CHECK_EQ (bCmm.size(), 2);
            CHECK_EQ (bCmm[0].isBundle(), false);
            CHECK_EQ (bCmm[0].isMessage(), true);
            
            CHECK_EQ (bCmm[1].isBundle(), false);
            CHECK_EQ (bCmm[1].isMessage(), true);
            
            CHECK_EQ (bCmm[0].getAsMessage().getAddressPattern(), "/t");
            CHECK_EQ (bCmm[0].getAsMessage().getNumberOfArguments(), 5);
            CHECK_EQ (bCmm[0].getAsMessage()[0].isInt32(), true);
            CHECK_EQ (bCmm[0].getAsMessage()[1].isInt64(), true);
            CHECK_EQ (bCmm[0].getAsMessage()[2].isFloat32(), true);
            CHECK_EQ (bCmm[0].getAsMessage()[3].isFloat64(), true);
            CHECK_EQ (bCmm[0].getAsMessage()[4].isString(), true);
            
            CHECK_EQ (bCmm[0].getAsMessage()[0].getInt32(), 1);
            CHECK_EQ (bCmm[0].getAsMessage()[1].getInt64(), 2);
            CHECK_EQ (bCmm[0].getAsMessage()[2].getFloat32(), 3.f);
            CHECK_EQ (bCmm[0].getAsMessage()[3].getFloat64(), 4.0);
            CHECK_EQ (bCmm[0].getAsMessage()[4].getString(), "Boom");
            
            CHECK_EQ (bCmm[1].getAsMessage().getAddressPattern(), "/t");
            CHECK_EQ (bCmm[1].getAsMessage().getNumberOfArguments(), 5);
            CHECK_EQ (bCmm[1].getAsMessage()[0].isInt32(), true);
            CHECK_EQ (bCmm[1].getAsMessage()[1].isInt64(), true);
            CHECK_EQ (bCmm[1].getAsMessage()[2].isFloat32(), true);
            CHECK_EQ (bCmm[1].getAsMessage()[3].isFloat64(), true);
            CHECK_EQ (bCmm[1].getAsMessage()[4].isString(), true);
            
            CHECK_EQ (bCmm[1].getAsMessage()[0].getInt32(), 1);
            CHECK_EQ (bCmm[1].getAsMessage()[1].getInt64(), 2);
            CHECK_EQ (bCmm[1].getAsMessage()[2].getFloat32(), 3.f);
            CHECK_EQ (bCmm[1].getAsMessage()[3].getFloat64(), 4.0);
            CHECK_EQ (bCmm[1].getAsMessage()[4].getString(), "Boom");
            
            OscBundle bCmmCopy (bCmm);
            
            CHECK_EQ (bCmmCopy.size(), 2);
            CHECK_EQ (bCmmCopy[0].isBundle(), false);
            CHECK_EQ (bCmmCopy[0].isMessage(), true);
            
            CHECK_EQ (bCmmCopy[1].isBundle(), false);
            CHECK_EQ (bCmmCopy[1].isMessage(), true);
            
            CHECK_EQ (bCmmCopy[0].getAsMessage().getAddressPattern(), "/t");
            CHECK_EQ (bCmmCopy[0].getAsMessage().getNumberOfArguments(), 5);
            CHECK_EQ (bCmmCopy[0].getAsMessage()[0].isInt32(), true);
            CHECK_EQ (bCmmCopy[0].getAsMessage()[1].isInt64(), true);
            CHECK_EQ (bCmmCopy[0].getAsMessage()[2].isFloat32(), true);
            CHECK_EQ (bCmmCopy[0].getAsMessage()[3].isFloat64(), true);
            CHECK_EQ (bCmmCopy[0].getAsMessage()[4].isString(), true);
            
            CHECK_EQ (bCmmCopy[0].getAsMessage()[0].getInt32(), 1);
            CHECK_EQ (bCmmCopy[0].getAsMessage()[1].getInt64(), 2);
            CHECK_EQ (bCmmCopy[0].getAsMessage()[2].getFloat32(), 3.f);
            CHECK_EQ (bCmmCopy[0].getAsMessage()[3].getFloat64(), 4.0);
            CHECK_EQ (bCmmCopy[0].getAsMessage()[4].getString(), "Boom");
            
            CHECK_EQ (bCmmCopy[1].getAsMessage().getAddressPattern(), "/t");
            CHECK_EQ (bCmmCopy[1].getAsMessage().getNumberOfArguments(), 5);
            CHECK_EQ (bCmmCopy[1].getAsMessage()[0].isInt32(), true);
            CHECK_EQ (bCmmCopy[1].getAsMessage()[1].isInt64(), true);
            CHECK_EQ (bCmmCopy[1].getAsMessage()[2].isFloat32(), true);
            CHECK_EQ (bCmmCopy[1].getAsMessage()[3].isFloat64(), true);
            CHECK_EQ (bCmmCopy[1].getAsMessage()[4].isString(), true);
            
            CHECK_EQ (bCmmCopy[1].getAsMessage()[0].getInt32(), 1);
            CHECK_EQ (bCmmCopy[1].getAsMessage()[1].getInt64(), 2);
            CHECK_EQ (bCmmCopy[1].getAsMessage()[2].getFloat32(), 3.f);
            CHECK_EQ (bCmmCopy[1].getAsMessage()[3].getFloat64(), 4.0);
            CHECK_EQ (bCmmCopy[1].getAsMessage()[4].getString(), "Boom");
            
            OscBundle bNested;
            bNested.addBundle (bCmm);
            bNested.addBundle (bCmm);
            
            CHECK_EQ (bNested.size(), 2);
            CHECK_EQ (bNested[0].isMessage(), false);
            CHECK_EQ (bNested[0].isBundle(), true);
            CHECK_EQ (bNested[0].getAsBundle()[0].isBundle(), false);
            CHECK_EQ (bNested[0].getAsBundle()[0].isMessage(), true);
            CHECK_EQ (bNested[0].getAsBundle()[1].isBundle(), false);
            CHECK_EQ (bNested[0].getAsBundle()[1].isMessage(), true);
            
            CHECK_EQ (bNested[1].isMessage(), false);
            CHECK_EQ (bNested[1].isBundle(), true);
            CHECK_EQ (bNested[1].getAsBundle()[0].isBundle(), false);
            CHECK_EQ (bNested[1].getAsBundle()[0].isMessage(), true);
            CHECK_EQ (bNested[1].getAsBundle()[1].isBundle(), false);
            CHECK_EQ (bNested[1].getAsBundle()[1].isMessage(), true);
            
            CHECK_EQ (bNested[0].getAsBundle().size(), 2);
            CHECK_EQ (bNested[1].getAsBundle().size(), 2);
            
            CHECK_EQ (bNested[0].getAsBundle()[0].getAsMessage().getAddressPattern(), "/t");
            CHECK_EQ (bNested[0].getAsBundle()[0].getAsMessage().getNumberOfArguments(), 5);
            CHECK_EQ (bNested[0].getAsBundle()[0].getAsMessage()[0].isInt32(), true);
            CHECK_EQ (bNested[0].getAsBundle()[0].getAsMessage()[1].isInt64(), true);
            CHECK_EQ (bNested[0].getAsBundle()[0].getAsMessage()[2].isFloat32(), true);
            CHECK_EQ (bNested[0].getAsBundle()[0].getAsMessage()[3].isFloat64(), true);
            CHECK_EQ (bNested[0].getAsBundle()[0].getAsMessage()[4].isString(), true);
            
            CHECK_EQ (bNested[0].getAsBundle()[0].getAsMessage()[0].getInt32(), 1);
            CHECK_EQ (bNested[0].getAsBundle()[0].getAsMessage()[1].getInt64(), 2);
            CHECK_EQ (bNested[0].getAsBundle()[0].getAsMessage()[2].getFloat32(), 3.f);
            CHECK_EQ (bNested[0].getAsBundle()[0].getAsMessage()[3].getFloat64(), 4.0);
            CHECK_EQ (bNested[0].getAsBundle()[0].getAsMessage()[4].getString(), "Boom");
            
            CHECK_EQ (bNested[0].getAsBundle()[1].getAsMessage().getAddressPattern(), "/t");
            CHECK_EQ (bNested[0].getAsBundle()[1].getAsMessage().getNumberOfArguments(), 5);
            CHECK_EQ (bNested[0].getAsBundle()[1].getAsMessage()[0].isInt32(), true);
            CHECK_EQ (bNested[0].getAsBundle()[1].getAsMessage()[1].isInt64(), true);
            CHECK_EQ (bNested[0].getAsBundle()[1].getAsMessage()[2].isFloat32(), true);
            CHECK_EQ (bNested[0].getAsBundle()[1].getAsMessage()[3].isFloat64(), true);
            CHECK_EQ (bNested[0].getAsBundle()[1].getAsMessage()[4].isString(), true);
            
            CHECK_EQ (bNested[0].getAsBundle()[1].getAsMessage()[0].getInt32(), 1);
            CHECK_EQ (bNested[0].getAsBundle()[1].getAsMessage()[1].getInt64(), 2);
            CHECK_EQ (bNested[0].getAsBundle()[1].getAsMessage()[2].getFloat32(), 3.f);
            CHECK_EQ (bNested[0].getAsBundle()[1].getAsMessage()[3].getFloat64(), 4.0);
            CHECK_EQ (bNested[0].getAsBundle()[1].getAsMessage()[4].getString(), "Boom");
            
            CHECK_EQ (bNested[1].getAsBundle()[0].getAsMessage().getAddressPattern(), "/t");
            CHECK_EQ (bNested[1].getAsBundle()[0].getAsMessage().getNumberOfArguments(), 5);
            CHECK_EQ (bNested[1].getAsBundle()[0].getAsMessage()[0].isInt32(), true);
            CHECK_EQ (bNested[1].getAsBundle()[0].getAsMessage()[1].isInt64(), true);
            CHECK_EQ (bNested[1].getAsBundle()[0].getAsMessage()[2].isFloat32(), true);
            CHECK_EQ (bNested[1].getAsBundle()[0].getAsMessage()[3].isFloat64(), true);
            CHECK_EQ (bNested[1].getAsBundle()[0].getAsMessage()[4].isString(), true);
            
            CHECK_EQ (bNested[1].getAsBundle()[0].getAsMessage()[0].getInt32(), 1);
            CHECK_EQ (bNested[1].getAsBundle()[0].getAsMessage()[1].getInt64(), 2);
            CHECK_EQ (bNested[1].getAsBundle()[0].getAsMessage()[2].getFloat32(), 3.f);
            CHECK_EQ (bNested[1].getAsBundle()[0].getAsMessage()[3].getFloat64(), 4.0);
            CHECK_EQ (bNested[1].getAsBundle()[0].getAsMessage()[4].getString(), "Boom");
            
            CHECK_EQ (bNested[1].getAsBundle()[1].getAsMessage().getAddressPattern(), "/t");
            CHECK_EQ (bNested[1].getAsBundle()[1].getAsMessage().getNumberOfArguments(), 5);
            CHECK_EQ (bNested[1].getAsBundle()[1].getAsMessage()[0].isInt32(), true);
            CHECK_EQ (bNested[1].getAsBundle()[1].getAsMessage()[1].isInt64(), true);
            CHECK_EQ (bNested[1].getAsBundle()[1].getAsMessage()[2].isFloat32(), true);
            CHECK_EQ (bNested[1].getAsBundle()[1].getAsMessage()[3].isFloat64(), true);
            CHECK_EQ (bNested[1].getAsBundle()[1].getAsMessage()[4].isString(), true);
            
            CHECK_EQ (bNested[1].getAsBundle()[1].getAsMessage()[0].getInt32(), 1);
            CHECK_EQ (bNested[1].getAsBundle()[1].getAsMessage()[1].getInt64(), 2);
            CHECK_EQ (bNested[1].getAsBundle()[1].getAsMessage()[2].getFloat32(), 3.f);
            CHECK_EQ (bNested[1].getAsBundle()[1].getAsMessage()[3].getFloat64(), 4.0);
            CHECK_EQ (bNested[1].getAsBundle()[1].getAsMessage()[4].getString(), "Boom");
            
            OscBundle bNestedCopy (bNested);
            
            CHECK_EQ (bNestedCopy.size(), 2);
            CHECK_EQ (bNestedCopy[0].isMessage(), false);
            CHECK_EQ (bNestedCopy[0].isBundle(), true);
            CHECK_EQ (bNestedCopy[0].getAsBundle()[0].isBundle(), false);
            CHECK_EQ (bNestedCopy[0].getAsBundle()[0].isMessage(), true);
            CHECK_EQ (bNestedCopy[0].getAsBundle()[1].isBundle(), false);
            CHECK_EQ (bNestedCopy[0].getAsBundle()[1].isMessage(), true);
            
            CHECK_EQ (bNestedCopy[1].isMessage(), false);
            CHECK_EQ (bNestedCopy[1].isBundle(), true);
            CHECK_EQ (bNestedCopy[1].getAsBundle()[0].isBundle(), false);
            CHECK_EQ (bNestedCopy[1].getAsBundle()[0].isMessage(), true);
            CHECK_EQ (bNestedCopy[1].getAsBundle()[1].isBundle(), false);
            CHECK_EQ (bNestedCopy[1].getAsBundle()[1].isMessage(), true);
            
            CHECK_EQ (bNestedCopy[0].getAsBundle().size(), 2);
            CHECK_EQ (bNestedCopy[1].getAsBundle().size(), 2);
            
            CHECK_EQ (bNestedCopy[0].getAsBundle()[0].getAsMessage().getAddressPattern(), "/t");
            CHECK_EQ (bNestedCopy[0].getAsBundle()[0].getAsMessage().getNumberOfArguments(), 5);
            CHECK_EQ (bNestedCopy[0].getAsBundle()[0].getAsMessage()[0].isInt32(), true);
            CHECK_EQ (bNestedCopy[0].getAsBundle()[0].getAsMessage()[1].isInt64(), true);
            CHECK_EQ (bNestedCopy[0].getAsBundle()[0].getAsMessage()[2].isFloat32(), true);
            CHECK_EQ (bNestedCopy[0].getAsBundle()[0].getAsMessage()[3].isFloat64(), true);
            CHECK_EQ (bNestedCopy[0].getAsBundle()[0].getAsMessage()[4].isString(), true);
            
            CHECK_EQ (bNestedCopy[0].getAsBundle()[0].getAsMessage()[0].getInt32(), 1);
            CHECK_EQ (bNestedCopy[0].getAsBundle()[0].getAsMessage()[1].getInt64(), 2);
            CHECK_EQ (bNestedCopy[0].getAsBundle()[0].getAsMessage()[2].getFloat32(), 3.f);
            CHECK_EQ (bNestedCopy[0].getAsBundle()[0].getAsMessage()[3].getFloat64(), 4.0);
            CHECK_EQ (bNestedCopy[0].getAsBundle()[0].getAsMessage()[4].getString(), "Boom");
            
            CHECK_EQ (bNestedCopy[0].getAsBundle()[1].getAsMessage().getAddressPattern(), "/t");
            CHECK_EQ (bNestedCopy[0].getAsBundle()[1].getAsMessage().getNumberOfArguments(), 5);
            CHECK_EQ (bNestedCopy[0].getAsBundle()[1].getAsMessage()[0].isInt32(), true);
            CHECK_EQ (bNestedCopy[0].getAsBundle()[1].getAsMessage()[1].isInt64(), true);
            CHECK_EQ (bNestedCopy[0].getAsBundle()[1].getAsMessage()[2].isFloat32(), true);
            CHECK_EQ (bNestedCopy[0].getAsBundle()[1].getAsMessage()[3].isFloat64(), true);
            CHECK_EQ (bNestedCopy[0].getAsBundle()[1].getAsMessage()[4].isString(), true);
            
            CHECK_EQ (bNestedCopy[0].getAsBundle()[1].getAsMessage()[0].getInt32(), 1);
            CHECK_EQ (bNestedCopy[0].getAsBundle()[1].getAsMessage()[1].getInt64(), 2);
            CHECK_EQ (bNestedCopy[0].getAsBundle()[1].getAsMessage()[2].getFloat32(), 3.f);
            CHECK_EQ (bNestedCopy[0].getAsBundle()[1].getAsMessage()[3].getFloat64(), 4.0);
            CHECK_EQ (bNestedCopy[0].getAsBundle()[1].getAsMessage()[4].getString(), "Boom");
            
            CHECK_EQ (bNestedCopy[1].getAsBundle()[0].getAsMessage().getAddressPattern(), "/t");
            CHECK_EQ (bNestedCopy[1].getAsBundle()[0].getAsMessage().getNumberOfArguments(), 5);
            CHECK_EQ (bNestedCopy[1].getAsBundle()[0].getAsMessage()[0].isInt32(), true);
            CHECK_EQ (bNestedCopy[1].getAsBundle()[0].getAsMessage()[1].isInt64(), true);
            CHECK_EQ (bNestedCopy[1].getAsBundle()[0].getAsMessage()[2].isFloat32(), true);
            CHECK_EQ (bNestedCopy[1].getAsBundle()[0].getAsMessage()[3].isFloat64(), true);
            CHECK_EQ (bNestedCopy[1].getAsBundle()[0].getAsMessage()[4].isString(), true);
            
            CHECK_EQ (bNestedCopy[1].getAsBundle()[0].getAsMessage()[0].getInt32(), 1);
            CHECK_EQ (bNestedCopy[1].getAsBundle()[0].getAsMessage()[1].getInt64(), 2);
            CHECK_EQ (bNestedCopy[1].getAsBundle()[0].getAsMessage()[2].getFloat32(), 3.f);
            CHECK_EQ (bNestedCopy[1].getAsBundle()[0].getAsMessage()[3].getFloat64(), 4.0);
            CHECK_EQ (bNestedCopy[1].getAsBundle()[0].getAsMessage()[4].getString(), "Boom");
            
            CHECK_EQ (bNestedCopy[1].getAsBundle()[1].getAsMessage().getAddressPattern(), "/t");
            CHECK_EQ (bNestedCopy[1].getAsBundle()[1].getAsMessage().getNumberOfArguments(), 5);
            CHECK_EQ (bNestedCopy[1].getAsBundle()[1].getAsMessage()[0].isInt32(), true);
            CHECK_EQ (bNestedCopy[1].getAsBundle()[1].getAsMessage()[1].isInt64(), true);
            CHECK_EQ (bNestedCopy[1].getAsBundle()[1].getAsMessage()[2].isFloat32(), true);
            CHECK_EQ (bNestedCopy[1].getAsBundle()[1].getAsMessage()[3].isFloat64(), true);
            CHECK_EQ (bNestedCopy[1].getAsBundle()[1].getAsMessage()[4].isString(), true);
            
            CHECK_EQ (bNestedCopy[1].getAsBundle()[1].getAsMessage()[0].getInt32(), 1);
            CHECK_EQ (bNestedCopy[1].getAsBundle()[1].getAsMessage()[1].getInt64(), 2);
            CHECK_EQ (bNestedCopy[1].getAsBundle()[1].getAsMessage()[2].getFloat32(), 3.f);
            CHECK_EQ (bNestedCopy[1].getAsBundle()[1].getAsMessage()[3].getFloat64(), 4.0);
            CHECK_EQ (bNestedCopy[1].getAsBundle()[1].getAsMessage()[4].getString(), "Boom");
        }
        
        {//assign bundle containing 2 message then bundle containing 2 bundles each containing 2 messages messages all have 5 arguments: /t 1(int32) 2(int64) 3.f(float32) 4.0(float64) "Boom"(string)
            OscMessage m ("/t");
            m.addInt32 (1);
            m.addInt64 (2);
            m.addFloat32 (3.f);
            m.addFloat64 (4.0);
            m.addString ("Boom");
            OscBundle bCmm;
            bCmm.addMessage (m);
            bCmm.addMessage (m);
            
            CHECK_EQ (bCmm.size(), 2);
            CHECK_EQ (bCmm[0].isBundle(), false);
            CHECK_EQ (bCmm[0].isMessage(), true);
            
            CHECK_EQ (bCmm[1].isBundle(), false);
            CHECK_EQ (bCmm[1].isMessage(), true);
            
            CHECK_EQ (bCmm[0].getAsMessage().getAddressPattern(), "/t");
            CHECK_EQ (bCmm[0].getAsMessage().getNumberOfArguments(), 5);
            CHECK_EQ (bCmm[0].getAsMessage()[0].isInt32(), true);
            CHECK_EQ (bCmm[0].getAsMessage()[1].isInt64(), true);
            CHECK_EQ (bCmm[0].getAsMessage()[2].isFloat32(), true);
            CHECK_EQ (bCmm[0].getAsMessage()[3].isFloat64(), true);
            CHECK_EQ (bCmm[0].getAsMessage()[4].isString(), true);
            
            CHECK_EQ (bCmm[0].getAsMessage()[0].getInt32(), 1);
            CHECK_EQ (bCmm[0].getAsMessage()[1].getInt64(), 2);
            CHECK_EQ (bCmm[0].getAsMessage()[2].getFloat32(), 3.f);
            CHECK_EQ (bCmm[0].getAsMessage()[3].getFloat64(), 4.0);
            CHECK_EQ (bCmm[0].getAsMessage()[4].getString(), "Boom");
            
            CHECK_EQ (bCmm[1].getAsMessage().getAddressPattern(), "/t");
            CHECK_EQ (bCmm[1].getAsMessage().getNumberOfArguments(), 5);
            CHECK_EQ (bCmm[1].getAsMessage()[0].isInt32(), true);
            CHECK_EQ (bCmm[1].getAsMessage()[1].isInt64(), true);
            CHECK_EQ (bCmm[1].getAsMessage()[2].isFloat32(), true);
            CHECK_EQ (bCmm[1].getAsMessage()[3].isFloat64(), true);
            CHECK_EQ (bCmm[1].getAsMessage()[4].isString(), true);
            
            CHECK_EQ (bCmm[1].getAsMessage()[0].getInt32(), 1);
            CHECK_EQ (bCmm[1].getAsMessage()[1].getInt64(), 2);
            CHECK_EQ (bCmm[1].getAsMessage()[2].getFloat32(), 3.f);
            CHECK_EQ (bCmm[1].getAsMessage()[3].getFloat64(), 4.0);
            CHECK_EQ (bCmm[1].getAsMessage()[4].getString(), "Boom");
            
            OscBundle bCmmCopy = bCmm;
            
            CHECK_EQ (bCmmCopy.size(), 2);
            CHECK_EQ (bCmmCopy[0].isBundle(), false);
            CHECK_EQ (bCmmCopy[0].isMessage(), true);
            
            CHECK_EQ (bCmmCopy[1].isBundle(), false);
            CHECK_EQ (bCmmCopy[1].isMessage(), true);
            
            CHECK_EQ (bCmmCopy[0].getAsMessage().getAddressPattern(), "/t");
            CHECK_EQ (bCmmCopy[0].getAsMessage().getNumberOfArguments(), 5);
            CHECK_EQ (bCmmCopy[0].getAsMessage()[0].isInt32(), true);
            CHECK_EQ (bCmmCopy[0].getAsMessage()[1].isInt64(), true);
            CHECK_EQ (bCmmCopy[0].getAsMessage()[2].isFloat32(), true);
            CHECK_EQ (bCmmCopy[0].getAsMessage()[3].isFloat64(), true);
            CHECK_EQ (bCmmCopy[0].getAsMessage()[4].isString(), true);
            
            CHECK_EQ (bCmmCopy[0].getAsMessage()[0].getInt32(), 1);
            CHECK_EQ (bCmmCopy[0].getAsMessage()[1].getInt64(), 2);
            CHECK_EQ (bCmmCopy[0].getAsMessage()[2].getFloat32(), 3.f);
            CHECK_EQ (bCmmCopy[0].getAsMessage()[3].getFloat64(), 4.0);
            CHECK_EQ (bCmmCopy[0].getAsMessage()[4].getString(), "Boom");
            
            CHECK_EQ (bCmmCopy[1].getAsMessage().getAddressPattern(), "/t");
            CHECK_EQ (bCmmCopy[1].getAsMessage().getNumberOfArguments(), 5);
            CHECK_EQ (bCmmCopy[1].getAsMessage()[0].isInt32(), true);
            CHECK_EQ (bCmmCopy[1].getAsMessage()[1].isInt64(), true);
            CHECK_EQ (bCmmCopy[1].getAsMessage()[2].isFloat32(), true);
            CHECK_EQ (bCmmCopy[1].getAsMessage()[3].isFloat64(), true);
            CHECK_EQ (bCmmCopy[1].getAsMessage()[4].isString(), true);
            
            CHECK_EQ (bCmmCopy[1].getAsMessage()[0].getInt32(), 1);
            CHECK_EQ (bCmmCopy[1].getAsMessage()[1].getInt64(), 2);
            CHECK_EQ (bCmmCopy[1].getAsMessage()[2].getFloat32(), 3.f);
            CHECK_EQ (bCmmCopy[1].getAsMessage()[3].getFloat64(), 4.0);
            CHECK_EQ (bCmmCopy[1].getAsMessage()[4].getString(), "Boom");
            
            OscBundle bNested;
            bNested.addBundle (bCmm);
            bNested.addBundle (bCmm);
            
            CHECK_EQ (bNested.size(), 2);
            CHECK_EQ (bNested[0].isMessage(), false);
            CHECK_EQ (bNested[0].isBundle(), true);
            CHECK_EQ (bNested[0].getAsBundle()[0].isBundle(), false);
            CHECK_EQ (bNested[0].getAsBundle()[0].isMessage(), true);
            CHECK_EQ (bNested[0].getAsBundle()[1].isBundle(), false);
            CHECK_EQ (bNested[0].getAsBundle()[1].isMessage(), true);
            
            CHECK_EQ (bNested[1].isMessage(), false);
            CHECK_EQ (bNested[1].isBundle(), true);
            CHECK_EQ (bNested[1].getAsBundle()[0].isBundle(), false);
            CHECK_EQ (bNested[1].getAsBundle()[0].isMessage(), true);
            CHECK_EQ (bNested[1].getAsBundle()[1].isBundle(), false);
            CHECK_EQ (bNested[1].getAsBundle()[1].isMessage(), true);
            
            CHECK_EQ (bNested[0].getAsBundle().size(), 2);
            CHECK_EQ (bNested[1].getAsBundle().size(), 2);
            
            CHECK_EQ (bNested[0].getAsBundle()[0].getAsMessage().getAddressPattern(), "/t");
            CHECK_EQ (bNested[0].getAsBundle()[0].getAsMessage().getNumberOfArguments(), 5);
            CHECK_EQ (bNested[0].getAsBundle()[0].getAsMessage()[0].isInt32(), true);
            CHECK_EQ (bNested[0].getAsBundle()[0].getAsMessage()[1].isInt64(), true);
            CHECK_EQ (bNested[0].getAsBundle()[0].getAsMessage()[2].isFloat32(), true);
            CHECK_EQ (bNested[0].getAsBundle()[0].getAsMessage()[3].isFloat64(), true);
            CHECK_EQ (bNested[0].getAsBundle()[0].getAsMessage()[4].isString(), true);
            
            CHECK_EQ (bNested[0].getAsBundle()[0].getAsMessage()[0].getInt32(), 1);
            CHECK_EQ (bNested[0].getAsBundle()[0].getAsMessage()[1].getInt64(), 2);
            CHECK_EQ (bNested[0].getAsBundle()[0].getAsMessage()[2].getFloat32(), 3.f);
            CHECK_EQ (bNested[0].getAsBundle()[0].getAsMessage()[3].getFloat64(), 4.0);
            CHECK_EQ (bNested[0].getAsBundle()[0].getAsMessage()[4].getString(), "Boom");
            
            CHECK_EQ (bNested[0].getAsBundle()[1].getAsMessage().getAddressPattern(), "/t");
            CHECK_EQ (bNested[0].getAsBundle()[1].getAsMessage().getNumberOfArguments(), 5);
            CHECK_EQ (bNested[0].getAsBundle()[1].getAsMessage()[0].isInt32(), true);
            CHECK_EQ (bNested[0].getAsBundle()[1].getAsMessage()[1].isInt64(), true);
            CHECK_EQ (bNested[0].getAsBundle()[1].getAsMessage()[2].isFloat32(), true);
            CHECK_EQ (bNested[0].getAsBundle()[1].getAsMessage()[3].isFloat64(), true);
            CHECK_EQ (bNested[0].getAsBundle()[1].getAsMessage()[4].isString(), true);
            
            CHECK_EQ (bNested[0].getAsBundle()[1].getAsMessage()[0].getInt32(), 1);
            CHECK_EQ (bNested[0].getAsBundle()[1].getAsMessage()[1].getInt64(), 2);
            CHECK_EQ (bNested[0].getAsBundle()[1].getAsMessage()[2].getFloat32(), 3.f);
            CHECK_EQ (bNested[0].getAsBundle()[1].getAsMessage()[3].getFloat64(), 4.0);
            CHECK_EQ (bNested[0].getAsBundle()[1].getAsMessage()[4].getString(), "Boom");
            
            CHECK_EQ (bNested[1].getAsBundle()[0].getAsMessage().getAddressPattern(), "/t");
            CHECK_EQ (bNested[1].getAsBundle()[0].getAsMessage().getNumberOfArguments(), 5);
            CHECK_EQ (bNested[1].getAsBundle()[0].getAsMessage()[0].isInt32(), true);
            CHECK_EQ (bNested[1].getAsBundle()[0].getAsMessage()[1].isInt64(), true);
            CHECK_EQ (bNested[1].getAsBundle()[0].getAsMessage()[2].isFloat32(), true);
            CHECK_EQ (bNested[1].getAsBundle()[0].getAsMessage()[3].isFloat64(), true);
            CHECK_EQ (bNested[1].getAsBundle()[0].getAsMessage()[4].isString(), true);
            
            CHECK_EQ (bNested[1].getAsBundle()[0].getAsMessage()[0].getInt32(), 1);
            CHECK_EQ (bNested[1].getAsBundle()[0].getAsMessage()[1].getInt64(), 2);
            CHECK_EQ (bNested[1].getAsBundle()[0].getAsMessage()[2].getFloat32(), 3.f);
            CHECK_EQ (bNested[1].getAsBundle()[0].getAsMessage()[3].getFloat64(), 4.0);
            CHECK_EQ (bNested[1].getAsBundle()[0].getAsMessage()[4].getString(), "Boom");
            
            CHECK_EQ (bNested[1].getAsBundle()[1].getAsMessage().getAddressPattern(), "/t");
            CHECK_EQ (bNested[1].getAsBundle()[1].getAsMessage().getNumberOfArguments(), 5);
            CHECK_EQ (bNested[1].getAsBundle()[1].getAsMessage()[0].isInt32(), true);
            CHECK_EQ (bNested[1].getAsBundle()[1].getAsMessage()[1].isInt64(), true);
            CHECK_EQ (bNested[1].getAsBundle()[1].getAsMessage()[2].isFloat32(), true);
            CHECK_EQ (bNested[1].getAsBundle()[1].getAsMessage()[3].isFloat64(), true);
            CHECK_EQ (bNested[1].getAsBundle()[1].getAsMessage()[4].isString(), true);
            
            CHECK_EQ (bNested[1].getAsBundle()[1].getAsMessage()[0].getInt32(), 1);
            CHECK_EQ (bNested[1].getAsBundle()[1].getAsMessage()[1].getInt64(), 2);
            CHECK_EQ (bNested[1].getAsBundle()[1].getAsMessage()[2].getFloat32(), 3.f);
            CHECK_EQ (bNested[1].getAsBundle()[1].getAsMessage()[3].getFloat64(), 4.0);
            CHECK_EQ (bNested[1].getAsBundle()[1].getAsMessage()[4].getString(), "Boom");
            
            OscBundle bNestedCopy = bNested;
            
            CHECK_EQ (bNestedCopy.size(), 2);
            CHECK_EQ (bNestedCopy[0].isMessage(), false);
            CHECK_EQ (bNestedCopy[0].isBundle(), true);
            CHECK_EQ (bNestedCopy[0].getAsBundle()[0].isBundle(), false);
            CHECK_EQ (bNestedCopy[0].getAsBundle()[0].isMessage(), true);
            CHECK_EQ (bNestedCopy[0].getAsBundle()[1].isBundle(), false);
            CHECK_EQ (bNestedCopy[0].getAsBundle()[1].isMessage(), true);
            
            CHECK_EQ (bNestedCopy[1].isMessage(), false);
            CHECK_EQ (bNestedCopy[1].isBundle(), true);
            CHECK_EQ (bNestedCopy[1].getAsBundle()[0].isBundle(), false);
            CHECK_EQ (bNestedCopy[1].getAsBundle()[0].isMessage(), true);
            CHECK_EQ (bNestedCopy[1].getAsBundle()[1].isBundle(), false);
            CHECK_EQ (bNestedCopy[1].getAsBundle()[1].isMessage(), true);
            
            CHECK_EQ (bNestedCopy[0].getAsBundle().size(), 2);
            CHECK_EQ (bNestedCopy[1].getAsBundle().size(), 2);
            
            CHECK_EQ (bNestedCopy[0].getAsBundle()[0].getAsMessage().getAddressPattern(), "/t");
            CHECK_EQ (bNestedCopy[0].getAsBundle()[0].getAsMessage().getNumberOfArguments(), 5);
            CHECK_EQ (bNestedCopy[0].getAsBundle()[0].getAsMessage()[0].isInt32(), true);
            CHECK_EQ (bNestedCopy[0].getAsBundle()[0].getAsMessage()[1].isInt64(), true);
            CHECK_EQ (bNestedCopy[0].getAsBundle()[0].getAsMessage()[2].isFloat32(), true);
            CHECK_EQ (bNestedCopy[0].getAsBundle()[0].getAsMessage()[3].isFloat64(), true);
            CHECK_EQ (bNestedCopy[0].getAsBundle()[0].getAsMessage()[4].isString(), true);
            
            CHECK_EQ (bNestedCopy[0].getAsBundle()[0].getAsMessage()[0].getInt32(), 1);
            CHECK_EQ (bNestedCopy[0].getAsBundle()[0].getAsMessage()[1].getInt64(), 2);
            CHECK_EQ (bNestedCopy[0].getAsBundle()[0].getAsMessage()[2].getFloat32(), 3.f);
            CHECK_EQ (bNestedCopy[0].getAsBundle()[0].getAsMessage()[3].getFloat64(), 4.0);
            CHECK_EQ (bNestedCopy[0].getAsBundle()[0].getAsMessage()[4].getString(), "Boom");
            
            CHECK_EQ (bNestedCopy[0].getAsBundle()[1].getAsMessage().getAddressPattern(), "/t");
            CHECK_EQ (bNestedCopy[0].getAsBundle()[1].getAsMessage().getNumberOfArguments(), 5);
            CHECK_EQ (bNestedCopy[0].getAsBundle()[1].getAsMessage()[0].isInt32(), true);
            CHECK_EQ (bNestedCopy[0].getAsBundle()[1].getAsMessage()[1].isInt64(), true);
            CHECK_EQ (bNestedCopy[0].getAsBundle()[1].getAsMessage()[2].isFloat32(), true);
            CHECK_EQ (bNestedCopy[0].getAsBundle()[1].getAsMessage()[3].isFloat64(), true);
            CHECK_EQ (bNestedCopy[0].getAsBundle()[1].getAsMessage()[4].isString(), true);
            
            CHECK_EQ (bNestedCopy[0].getAsBundle()[1].getAsMessage()[0].getInt32(), 1);
            CHECK_EQ (bNestedCopy[0].getAsBundle()[1].getAsMessage()[1].getInt64(), 2);
            CHECK_EQ (bNestedCopy[0].getAsBundle()[1].getAsMessage()[2].getFloat32(), 3.f);
            CHECK_EQ (bNestedCopy[0].getAsBundle()[1].getAsMessage()[3].getFloat64(), 4.0);
            CHECK_EQ (bNestedCopy[0].getAsBundle()[1].getAsMessage()[4].getString(), "Boom");
            
            CHECK_EQ (bNestedCopy[1].getAsBundle()[0].getAsMessage().getAddressPattern(), "/t");
            CHECK_EQ (bNestedCopy[1].getAsBundle()[0].getAsMessage().getNumberOfArguments(), 5);
            CHECK_EQ (bNestedCopy[1].getAsBundle()[0].getAsMessage()[0].isInt32(), true);
            CHECK_EQ (bNestedCopy[1].getAsBundle()[0].getAsMessage()[1].isInt64(), true);
            CHECK_EQ (bNestedCopy[1].getAsBundle()[0].getAsMessage()[2].isFloat32(), true);
            CHECK_EQ (bNestedCopy[1].getAsBundle()[0].getAsMessage()[3].isFloat64(), true);
            CHECK_EQ (bNestedCopy[1].getAsBundle()[0].getAsMessage()[4].isString(), true);
            
            CHECK_EQ (bNestedCopy[1].getAsBundle()[0].getAsMessage()[0].getInt32(), 1);
            CHECK_EQ (bNestedCopy[1].getAsBundle()[0].getAsMessage()[1].getInt64(), 2);
            CHECK_EQ (bNestedCopy[1].getAsBundle()[0].getAsMessage()[2].getFloat32(), 3.f);
            CHECK_EQ (bNestedCopy[1].getAsBundle()[0].getAsMessage()[3].getFloat64(), 4.0);
            CHECK_EQ (bNestedCopy[1].getAsBundle()[0].getAsMessage()[4].getString(), "Boom");
            
            CHECK_EQ (bNestedCopy[1].getAsBundle()[1].getAsMessage().getAddressPattern(), "/t");
            CHECK_EQ (bNestedCopy[1].getAsBundle()[1].getAsMessage().getNumberOfArguments(), 5);
            CHECK_EQ (bNestedCopy[1].getAsBundle()[1].getAsMessage()[0].isInt32(), true);
            CHECK_EQ (bNestedCopy[1].getAsBundle()[1].getAsMessage()[1].isInt64(), true);
            CHECK_EQ (bNestedCopy[1].getAsBundle()[1].getAsMessage()[2].isFloat32(), true);
            CHECK_EQ (bNestedCopy[1].getAsBundle()[1].getAsMessage()[3].isFloat64(), true);
            CHECK_EQ (bNestedCopy[1].getAsBundle()[1].getAsMessage()[4].isString(), true);
            
            CHECK_EQ (bNestedCopy[1].getAsBundle()[1].getAsMessage()[0].getInt32(), 1);
            CHECK_EQ (bNestedCopy[1].getAsBundle()[1].getAsMessage()[1].getInt64(), 2);
            CHECK_EQ (bNestedCopy[1].getAsBundle()[1].getAsMessage()[2].getFloat32(), 3.f);
            CHECK_EQ (bNestedCopy[1].getAsBundle()[1].getAsMessage()[3].getFloat64(), 4.0);
            CHECK_EQ (bNestedCopy[1].getAsBundle()[1].getAsMessage()[4].getString(), "Boom");
        }
        
        {//move bundle containing 2 messages each with 5 arguments: /t 1(int32) 2(int64) 3.f(float32) 4.0(float64) "Boom"(string)
            OscMessage m ("/t");
            m.addInt32 (1);
            m.addInt64 (2);
            m.addFloat32 (3.f);
            m.addFloat64 (4.0);
            m.addString ("Boom");
            OscBundle bCmm;
            bCmm.addMessage (m);
            bCmm.addMessage (m);
            
            CHECK_EQ (bCmm.size(), 2);
            CHECK_EQ (bCmm[0].isBundle(), false);
            CHECK_EQ (bCmm[0].isMessage(), true);
            
            CHECK_EQ (bCmm[1].isBundle(), false);
            CHECK_EQ (bCmm[1].isMessage(), true);
            
            CHECK_EQ (bCmm[0].getAsMessage().getAddressPattern(), "/t");
            CHECK_EQ (bCmm[0].getAsMessage().getNumberOfArguments(), 5);
            CHECK_EQ (bCmm[0].getAsMessage()[0].isInt32(), true);
            CHECK_EQ (bCmm[0].getAsMessage()[1].isInt64(), true);
            CHECK_EQ (bCmm[0].getAsMessage()[2].isFloat32(), true);
            CHECK_EQ (bCmm[0].getAsMessage()[3].isFloat64(), true);
            CHECK_EQ (bCmm[0].getAsMessage()[4].isString(), true);
            
            CHECK_EQ (bCmm[0].getAsMessage()[0].getInt32(), 1);
            CHECK_EQ (bCmm[0].getAsMessage()[1].getInt64(), 2);
            CHECK_EQ (bCmm[0].getAsMessage()[2].getFloat32(), 3.f);
            CHECK_EQ (bCmm[0].getAsMessage()[3].getFloat64(), 4.0);
            CHECK_EQ (bCmm[0].getAsMessage()[4].getString(), "Boom");
            
            CHECK_EQ (bCmm[1].getAsMessage().getAddressPattern(), "/t");
            CHECK_EQ (bCmm[1].getAsMessage().getNumberOfArguments(), 5);
            CHECK_EQ (bCmm[1].getAsMessage()[0].isInt32(), true);
            CHECK_EQ (bCmm[1].getAsMessage()[1].isInt64(), true);
            CHECK_EQ (bCmm[1].getAsMessage()[2].isFloat32(), true);
            CHECK_EQ (bCmm[1].getAsMessage()[3].isFloat64(), true);
            CHECK_EQ (bCmm[1].getAsMessage()[4].isString(), true);
            
            CHECK_EQ (bCmm[1].getAsMessage()[0].getInt32(), 1);
            CHECK_EQ (bCmm[1].getAsMessage()[1].getInt64(), 2);
            CHECK_EQ (bCmm[1].getAsMessage()[2].getFloat32(), 3.f);
            CHECK_EQ (bCmm[1].getAsMessage()[3].getFloat64(), 4.0);
            CHECK_EQ (bCmm[1].getAsMessage()[4].getString(), "Boom");
            
            OscBundle bCmmCopy (std::move (bCmm));
            CHECK_EQ (bCmm.isEmpty(), true);
            CHECK_EQ (bCmm.isValid(), false);
            
            CHECK_EQ (bCmmCopy.size(), 2);
            CHECK_EQ (bCmmCopy[0].isBundle(), false);
            CHECK_EQ (bCmmCopy[0].isMessage(), true);
            
            CHECK_EQ (bCmmCopy[1].isBundle(), false);
            CHECK_EQ (bCmmCopy[1].isMessage(), true);
            
            CHECK_EQ (bCmmCopy[0].getAsMessage().getAddressPattern(), "/t");
            CHECK_EQ (bCmmCopy[0].getAsMessage().getNumberOfArguments(), 5);
            CHECK_EQ (bCmmCopy[0].getAsMessage()[0].isInt32(), true);
            CHECK_EQ (bCmmCopy[0].getAsMessage()[1].isInt64(), true);
            CHECK_EQ (bCmmCopy[0].getAsMessage()[2].isFloat32(), true);
            CHECK_EQ (bCmmCopy[0].getAsMessage()[3].isFloat64(), true);
            CHECK_EQ (bCmmCopy[0].getAsMessage()[4].isString(), true);
            
            CHECK_EQ (bCmmCopy[0].getAsMessage()[0].getInt32(), 1);
            CHECK_EQ (bCmmCopy[0].getAsMessage()[1].getInt64(), 2);
            CHECK_EQ (bCmmCopy[0].getAsMessage()[2].getFloat32(), 3.f);
            CHECK_EQ (bCmmCopy[0].getAsMessage()[3].getFloat64(), 4.0);
            CHECK_EQ (bCmmCopy[0].getAsMessage()[4].getString(), "Boom");
            
            CHECK_EQ (bCmmCopy[1].getAsMessage().getAddressPattern(), "/t");
            CHECK_EQ (bCmmCopy[1].getAsMessage().getNumberOfArguments(), 5);
            CHECK_EQ (bCmmCopy[1].getAsMessage()[0].isInt32(), true);
            CHECK_EQ (bCmmCopy[1].getAsMessage()[1].isInt64(), true);
            CHECK_EQ (bCmmCopy[1].getAsMessage()[2].isFloat32(), true);
            CHECK_EQ (bCmmCopy[1].getAsMessage()[3].isFloat64(), true);
            CHECK_EQ (bCmmCopy[1].getAsMessage()[4].isString(), true);
            
            CHECK_EQ (bCmmCopy[1].getAsMessage()[0].getInt32(), 1);
            CHECK_EQ (bCmmCopy[1].getAsMessage()[1].getInt64(), 2);
            CHECK_EQ (bCmmCopy[1].getAsMessage()[2].getFloat32(), 3.f);
            CHECK_EQ (bCmmCopy[1].getAsMessage()[3].getFloat64(), 4.0);
            CHECK_EQ (bCmmCopy[1].getAsMessage()[4].getString(), "Boom");
        }
    }

    TEST_CASE ("OscBundleIteratorTest")
    {
        //bundle containing 2 bundles each containing 2 messages each 5 arguments: /t 1(int32) 2(int64) 3.f(float32) 4.0(float64) "Boom"(string)
        
        char data[] = {0x23,0x62,0x75,0x6E,0x64,0x6C,0x65,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x70,0x23,0x62,0x75,0x6E,0x64,0x6C,0x65,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x2C,0x2F,0x74,0x00,0x00,0x2C,0x69,0x68,0x66,0x64,0x73,0x00,0x00,0x00,0x00,0x00,0x01,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x02,0x40,0x40,0x00,0x00,0x40,0x10,0x00,0x00,0x00,0x00,0x00,0x00,0x42,0x6F,0x6F,0x6D,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x2C,0x2F,0x74,0x00,0x00,0x2C,0x69,0x68,0x66,0x64,0x73,0x00,0x00,0x00,0x00,0x00,0x01,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x02,0x40,0x40,0x00,0x00,0x40,0x10,0x00,0x00,0x00,0x00,0x00,0x00,0x42,0x6F,0x6F,0x6D,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x70,0x23,0x62,0x75,0x6E,0x64,0x6C,0x65,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x2C,0x2F,0x74,0x00,0x00,0x2C,0x69,0x68,0x66,0x64,0x73,0x00,0x00,0x00,0x00,0x00,0x01,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x02,0x40,0x40,0x00,0x00,0x40,0x10,0x00,0x00,0x00,0x00,0x00,0x00,0x42,0x6F,0x6F,0x6D,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x2C,0x2F,0x74,0x00,0x00,0x2C,0x69,0x68,0x66,0x64,0x73,0x00,0x00,0x00,0x00,0x00,0x01,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x02,0x40,0x40,0x00,0x00,0x40,0x10,0x00,0x00,0x00,0x00,0x00,0x00,0x42,0x6F,0x6F,0x6D,0x00,0x00,0x00,0x00};
        
        OscBundle b = OscBundle::createFromEncodedData (data, sizeof (data));
        
        int outerBundleCounter = 0;
        int innerBundleCounter = 0;
        int messageCounter = 0;

        for (const auto& co : b)
        {
            outerBundleCounter++;
            CHECK_EQ (co->isBundle(), true);
            for (const auto& ci : co->getAsBundle())
            {
                innerBundleCounter++;
                CHECK_EQ (ci->isMessage(), true);
                for (const auto& a : ci->getAsMessage())
                {
                    CHECK_EQ (a.getType() != 0, true);//just to stop warning
                    messageCounter++;
                }
            }
        }
        CHECK_EQ (outerBundleCounter, 2);
        CHECK_EQ (innerBundleCounter, 4);
        CHECK_EQ (messageCounter, 20);

    }

    TEST_CASE ("OscBundleEqualityTests")
    {
        OscMessage m1 ("/address", 1, 2.f, 3.0, "four");
        OscMessage m2 ("/address", 1, 2.f, 3.0, "four");
        OscMessage m3 ("/addrest", 1, 2.f, 3.0, "four");
        OscMessage m4 ("/address", 2, 2.f, 3.0, "four");
        OscMessage m5 ("/address", 1, 3.f, 3.0, "four");
        OscMessage m6 ("/address", 1, 2.f, 4.0, "four");
        OscMessage m7 ("/address", 1, 2.f, 3.0, "five");
        
        OscBundle b1;
        b1.addMessage (m1);
        
        OscBundle b2;
        b2.addMessage (m2);
        
        OscBundle b3;
        b3.addMessage (m3);
        
        OscBundle b4;
        b4.addMessage (m4);
        
        OscBundle b5;
        b5.addMessage (m5);
        
        OscBundle b6;
        b6.addMessage (m6);
        
        OscBundle b7;
        b7.addMessage (m7);
        
        CHECK_EQ (b1 == b2, true);
        CHECK_EQ (b1 == b3, false);
        CHECK_EQ (b1 == b4, false);
        CHECK_EQ (b1 == b5, false);
        CHECK_EQ (b1 == b6, false);
        CHECK_EQ (b1 == b7, false);
        
        CHECK_EQ (b1 != b2, false);
        CHECK_EQ (b1 != b3, true);
        CHECK_EQ (b1 != b4, true);
        CHECK_EQ (b1 != b5, true);
        CHECK_EQ (b1 != b6, true);
        CHECK_EQ (b1 != b7, true);
    }
}
