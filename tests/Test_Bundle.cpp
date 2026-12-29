#include "doctest.h"
#include "TestHelpers.h"

//=============================================================
TEST_SUITE ("OscBundleTests")
{
    TEST_CASE ("OscBundleDecodeTests")
    {
        {//valid but empty bundle
            char data[] = {0x23,0x62,0x75,0x6E,0x64,0x6C,0x65,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00};
            auto b = decodeForTest<osc::Bundle> (data, sizeof (data));
            CHECK_EQ (b.isEmpty(), true);
            CHECK_EQ (b.isValid(), true);
            CHECK_EQ (b.size(), 0);
        }
        {//invalid empty bundle
            char data[] = {0x23,0x62,0x75,0x6E,0x64,0x6C,0x65,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00};
            auto b = decodeForTest<osc::Bundle> (data, sizeof (data));
            CHECK_EQ (b.isValid(), false);
            CHECK_EQ (b.isEmpty(), true);
            CHECK_EQ (b.size(), 0);
        }
        {//bundle containing one message: /t
            char data[] = {0x23,0x62,0x75,0x6E,0x64,0x6C,0x65,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x08,0x2F,0x74,0x00,0x00,0x2C,0x00,0x00,0x00};
            
            auto b = decodeForTest<osc::Bundle> (data, sizeof (data));
            CHECK_EQ (b.isEmpty(), false);
            CHECK_EQ (b.size(), 1);
            osc::Message m (b[0].getAsMessage());
            CHECK_EQ (m.getAddressPattern(), "/t");
            CHECK_EQ (m.getNumberOfArguments(), 0);
        }
        {//bundle containing one message with 5 arguments: /t 1(int32) 2(int64) 3.f(float32) 4.0(float64) "Boom"(string)
            char data[] = {0x23,0x62,0x75,0x6E,0x64,0x6C,0x65,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x2C,0x2F,0x74,0x00,0x00,0x2C,0x69,0x68,0x66,0x64,0x73,0x00,0x00,0x00,0x00,0x00,0x01,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x02,0x40,0x40,0x00,0x00,0x40,0x10,0x00,0x00,0x00,0x00,0x00,0x00,0x42,0x6F,0x6F,0x6D,0x00,0x00,0x00,0x00};
            
            auto b = decodeForTest<osc::Bundle> (data, sizeof (data));
            CHECK_EQ (b.isEmpty(), false);
            CHECK_EQ (b.size(), 1);
            osc::Message m (b[0].getAsMessage());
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
            auto b = decodeForTest<osc::Bundle> (data, sizeof (data));
            CHECK_EQ (b.isEmpty(), false);
            CHECK_EQ (b.size(), 2);
            osc::Message m (b[0].getAsMessage());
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
            osc::Message m2 (b[1].getAsMessage());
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
            
            auto b = decodeForTest<osc::Bundle> (data, sizeof (data));
            CHECK_EQ (b.isValid(), true);
            CHECK_EQ (b.isEmpty(), false);
            CHECK_EQ (b.size(), 1);
            CHECK_EQ (b[0].isBundle(), true);
            osc::Bundle& bNest (b[0].getAsBundle());
            CHECK_EQ (bNest.isEmpty(), true);
        }
        
        {//bundle containing a bundle containing a message 5 arguments: /t 1(int32) 2(int64) 3.f(float32) 4.0(float64) "Boom"(string)
            char data[] = {0x23,0x62,0x75,0x6E,0x64,0x6C,0x65,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x40,0x23,0x62,0x75,0x6E,0x64,0x6C,0x65,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x2C,0x2F,0x74,0x00,0x00,0x2C,0x69,0x68,0x66,0x64,0x73,0x00,0x00,0x00,0x00,0x00,0x01,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x02,0x40,0x40,0x00,0x00,0x40,0x10,0x00,0x00,0x00,0x00,0x00,0x00,0x42,0x6F,0x6F,0x6D,0x00,0x00,0x00,0x00};
            
            auto b = decodeForTest<osc::Bundle> (data, sizeof (data));
            CHECK_EQ (b.isValid(), true);
            CHECK_EQ (b.isEmpty(), false);
            CHECK_EQ (b.size(), 1);
            CHECK_EQ (b[0].isBundle(), true);
            
            osc::Bundle& bNest (b[0].getAsBundle());
            CHECK_EQ (bNest.isEmpty(), false);
            CHECK_EQ (bNest.size(), 1);
            
            osc::Message& m (bNest[0].getAsMessage());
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
            
            auto b = decodeForTest<osc::Bundle> (data, sizeof (data));
            CHECK_EQ (b.isValid(), true);
            CHECK_EQ (b.isEmpty(), false);
            CHECK_EQ (b.size(), 1);
            CHECK_EQ (b[0].isBundle(), true);
            
            osc::Bundle& bNest (b[0].getAsBundle());
            CHECK_EQ (bNest.isEmpty(), false);
            CHECK_EQ (bNest.size(), 2);
            
            {
            osc::Message& m (bNest[0].getAsMessage());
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
            
            osc::Message& m (bNest[1].getAsMessage());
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
            
            auto b = decodeForTest<osc::Bundle> (data, sizeof (data));
            CHECK_EQ (b.isValid(), true);
            CHECK_EQ (b.isEmpty(), false);
            CHECK_EQ (b.size(), 2);
            CHECK_EQ (b[0].isBundle(), true);
            
            {
                osc::Bundle& bNest (b[0].getAsBundle());
                CHECK_EQ (bNest.isEmpty(), false);
                CHECK_EQ (bNest.size(), 2);
                
                {
                    osc::Message& m (bNest[0].getAsMessage());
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
                
                osc::Message& m (bNest[1].getAsMessage());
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
                osc::Bundle& bNest (b[1].getAsBundle());
                CHECK_EQ (bNest.isEmpty(), false);
                CHECK_EQ (bNest.size(), 2);
                
                {
                    osc::Message& m (bNest[0].getAsMessage());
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
                
                osc::Message& m (bNest[1].getAsMessage());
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
            osc::Bundle b (osc::TimeTag (0));
            CHECK_EQ (b.isEmpty(), true);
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
            osc::Message m ("/t");
            osc::Bundle b (osc::TimeTag (0));
            b.add (m);
            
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
                osc::Message m ("/t");
                m.addInt32 (1);
                m.addInt64 (2);
                m.addFloat32 (3.f);
                m.addFloat64 (4.0);
                m.addString ("Boom");
                osc::Bundle b (osc::TimeTag (0));
                b.add (m);
                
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
            osc::Message m ("/t");
            m.addInt32 (1);
            m.addInt64 (2);
            m.addFloat32 (3.f);
            m.addFloat64 (4.0);
            m.addString ("Boom");
            osc::Bundle b (osc::TimeTag (0));
            b.add (m);
            b.add (m);
            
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
            osc::Bundle bToAdd (osc::TimeTag (0));
            osc::Bundle b (osc::TimeTag (0));
            b.add (bToAdd);
            
            CHECK_EQ (b.isEmpty(), false);
            CHECK_EQ (b.size(), 1);
            CHECK_EQ (b[0].isBundle(), true);
            osc::Bundle& bNest (b[0].getAsBundle());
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
            osc::Message mToAdd ("/t");
            mToAdd.addInt32 (1);
            mToAdd.addInt64 (2);
            mToAdd.addFloat32 (3.f);
            mToAdd.addFloat64 (4.0);
            mToAdd.addString ("Boom");
            osc::Bundle bToAdd (osc::TimeTag (0));
            bToAdd.add (mToAdd);
            osc::Bundle b (osc::TimeTag (0));
            b.add (bToAdd);
            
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
            osc::Message mToAdd ("/t");
            mToAdd.addInt32 (1);
            mToAdd.addInt64 (2);
            mToAdd.addFloat32 (3.f);
            mToAdd.addFloat64 (4.0);
            mToAdd.addString ("Boom");
            osc::Bundle bToAdd (osc::TimeTag (0));
            bToAdd.add (mToAdd);
            bToAdd.add (mToAdd);
            osc::Bundle b (osc::TimeTag (0));
            b.add (bToAdd);
            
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
            osc::Message mToAdd ("/t");
            mToAdd.addInt32 (1);
            mToAdd.addInt64 (2);
            mToAdd.addFloat32 (3.f);
            mToAdd.addFloat64 (4.0);
            mToAdd.addString ("Boom");
            osc::Bundle bToAdd (osc::TimeTag (0));
            bToAdd.add (mToAdd);
            bToAdd.add (mToAdd);
            osc::Bundle b (osc::TimeTag (0));
            b.add (bToAdd);
            b.add (bToAdd);
            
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
            osc::Message m ("/t");
            m.addInt32 (1);
            m.addInt64 (2);
            m.addFloat32 (3.f);
            m.addFloat64 (4.0);
            m.addString ("Boom");
            osc::Bundle bCmm (osc::TimeTag (0));
            bCmm.add (m);
            bCmm.add (m);
            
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
            
            osc::Bundle bCmmCopy (bCmm);
            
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
            
            osc::Bundle bNested (osc::TimeTag (0));
            bNested.add (bCmm);
            bNested.add (bCmm);
            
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
            
            osc::Bundle bNestedCopy (bNested);
            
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
            osc::Message m ("/t");
            m.addInt32 (1);
            m.addInt64 (2);
            m.addFloat32 (3.f);
            m.addFloat64 (4.0);
            m.addString ("Boom");
            osc::Bundle bCmm (osc::TimeTag (0));
            bCmm.add (m);
            bCmm.add (m);
            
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
            
            osc::Bundle bCmmCopy = bCmm;
            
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
            
            osc::Bundle bNested (osc::TimeTag (0));
            bNested.add (bCmm);
            bNested.add (bCmm);
            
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
            
            osc::Bundle bNestedCopy = bNested;
            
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
            osc::Message m ("/t");
            m.addInt32 (1);
            m.addInt64 (2);
            m.addFloat32 (3.f);
            m.addFloat64 (4.0);
            m.addString ("Boom");
            osc::Bundle bCmm (osc::TimeTag (0));
            bCmm.add (m);
            bCmm.add (m);
            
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
            
            osc::Bundle bCmmCopy (std::move (bCmm));
            CHECK_EQ (bCmm.isEmpty(), true);
            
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
        
        auto b = decodeForTest<osc::Bundle> (data, sizeof (data));
        
        int outerBundleCounter = 0;
        int innerBundleCounter = 0;
        int messageCounter = 0;

        for (const auto& co : b)
        {
            outerBundleCounter++;
            CHECK_EQ (co.isBundle(), true);
            for (const auto& ci : co.getAsBundle())
            {
                innerBundleCounter++;
                CHECK_EQ (ci.isMessage(), true);
                for (const auto& a : ci.getAsMessage())
                {
                    (void) a;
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
        osc::Message m1 ("/address", 1, 2.f, 3.0, "four");
        osc::Message m2 ("/address", 1, 2.f, 3.0, "four");
        osc::Message m3 ("/addrest", 1, 2.f, 3.0, "four");
        osc::Message m4 ("/address", 2, 2.f, 3.0, "four");
        osc::Message m5 ("/address", 1, 3.f, 3.0, "four");
        osc::Message m6 ("/address", 1, 2.f, 4.0, "four");
        osc::Message m7 ("/address", 1, 2.f, 3.0, "five");
        
        osc::Bundle b1 (osc::TimeTag (0));
        b1.add (m1);
        
        osc::Bundle b2 (osc::TimeTag (0));
        b2.add (m2);
        
        osc::Bundle b3 (osc::TimeTag (0));
        b3.add (m3);
        
        osc::Bundle b4 (osc::TimeTag (0));
        b4.add (m4);
        
        osc::Bundle b5 (osc::TimeTag (0));
        b5.add (m5);
        
        osc::Bundle b6 (osc::TimeTag (0));
        b6.add (m6);
        
        osc::Bundle b7 (osc::TimeTag (0));
        b7.add (m7);
        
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

//=============================================================
TEST_SUITE ("Bundle behaviour")
{
    TEST_CASE ("Content of either type can be added")
    {
        osc::Bundle inner, bundle;
        const osc::Packet packet (osc::Message ("/a", 1));
        bundle.add (packet);
        bundle.add (inner);
        bundle.add (osc::Message()); // ignored, as it has no address pattern
        REQUIRE (bundle.size() == 2);
        CHECK (bundle[0] == packet);
        CHECK (bundle[1].isBundle());
    }

    TEST_CASE ("Nested bundles keep their own time tags")
    {
        osc::Bundle inner (osc::TimeTag (20)), outer (osc::TimeTag (10));
        inner.add (osc::Message ("/inner"));
        outer.add (inner);
        outer.add (osc::Message ("/outer"));

        const auto data = outer.encode();
        const auto decoded = osc::Packet::decode (data.data(), data.size());
        REQUIRE (decoded);
        CHECK (decoded->getAsBundle() == outer);

        std::vector<std::pair<std::string, uint64_t>> visited;
        decoded->forEachMessage ([&] (const osc::Message& message, osc::TimeTag timeTag)
        {
            visited.emplace_back (message.getAddressPattern(), timeTag.value);
        });
        CHECK (visited == std::vector<std::pair<std::string, uint64_t>> { { "/inner", 20 }, { "/outer", 10 } });
    }

    TEST_CASE ("A bundle can be reused after it is cleared")
    {
        osc::Bundle bundle (osc::TimeTag (5));
        bundle.add (osc::Message ("/a"));
        bundle.clear();
        CHECK (bundle == osc::Bundle());
        bundle.add (osc::Message ("/b"));
        const auto data = bundle.encode();
        CHECK (osc::Bundle::decode (data.data(), data.size()));
    }
}
